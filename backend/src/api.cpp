#include "benchmark.h"
#include "dataset.h"

#include <httplib.h>

#include <string>

static void addCorsHeaders(httplib::Response& response) {
    response.set_header("Access-Control-Allow-Origin", "http://localhost:5173");
    response.set_header("Access-Control-Allow-Methods", "GET, OPTIONS");
    response.set_header("Access-Control-Allow-Headers", "Content-Type");
}

static void sendJson(httplib::Response& response, const std::string& body, int status = 200) {
    addCorsHeaders(response);
    response.status = status;
    response.set_content(body, "application/json");
}

static std::string boolJson(bool value) {
    return value ? "true" : "false";
}

static bool parseInteger(const std::string& text, int& value) {
    if (text.empty()) {
        return false;
    }

    int position = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        position = 1;
    }

    if (position == static_cast<int>(text.size())) {
        return false;
    }

    long long parsed = 0;
    while (position < static_cast<int>(text.size())) {
        char character = text[position];
        if (character < '0' || character > '9') {
            return false;
        }
        parsed = parsed * 10 + (character - '0');
        if (parsed > 2147483648LL) {
            return false;
        }
        position++;
    }

    if (negative) {
        parsed = -parsed;
    }
    if (parsed < -2147483648LL || parsed > 2147483647LL) {
        return false;
    }

    value = static_cast<int>(parsed);
    return true;
}

static bool parseInputSizes(const std::string& text, int values[], int& count) {
    if (text.empty()) {
        return false;
    }

    int start = 0;
    while (start < static_cast<int>(text.size())) {
        if (count >= MAX_CONFIGURED_BENCHMARK_SIZES) {
            return false;
        }
        int comma = start;
        while (comma < static_cast<int>(text.size()) && text[comma] != ',') {
            comma++;
        }
        int value;
        if (comma == start || !parseInteger(text.substr(start, comma - start), value)) {
            return false;
        }
        values[count++] = value;
        if (comma == static_cast<int>(text.size())) {
            break;
        }
        start = comma + 1;
        if (start == static_cast<int>(text.size())) {
            return false;
        }
    }
    return count > 0;
}

void runApiServer(Dataset& dataset) {
    httplib::Server server;

    server.Options(R"(/.*)", [](const httplib::Request&, httplib::Response& response) {
        addCorsHeaders(response);
        response.status = 204;
    });

    server.Get("/api/health", [&dataset](const httplib::Request&, httplib::Response& response) {
        std::string body = "{\"status\":\"ok\",\"datasetLoaded\":"
            + boolJson(dataset.loaded);
        if (!dataset.loaded) {
            body += ",\"message\":\"" + dataset.errorMessage + "\"";
        }
        body += "}";
        sendJson(response, body);
    });

    server.Get("/api/stats", [&dataset](const httplib::Request&, httplib::Response& response) {
        std::string body = "{\"datasetLoaded\":" + boolJson(dataset.loaded)
            + ",\"totalUsers\":" + std::to_string(dataset.totalUsers)
            + ",\"totalFriendshipEdges\":" + std::to_string(dataset.totalEdges);
        if (!dataset.loaded) {
            body += ",\"message\":\"" + dataset.errorMessage + "\"";
        }
        body += "}";
        sendJson(response, body);
    });

    server.Get("/api/users", [&dataset](const httplib::Request& request, httplib::Response& response) {
        if (!dataset.loaded) {
            sendJson(response, "{\"error\":\"Dataset is not loaded.\"}", 503);
            return;
        }

        int limit = 20;
        int offset = 0;
        if (request.has_param("limit") && !parseInteger(request.get_param_value("limit"), limit)) {
            sendJson(response, "{\"error\":\"limit must be an integer.\"}", 400);
            return;
        }
        if (request.has_param("offset") && !parseInteger(request.get_param_value("offset"), offset)) {
            sendJson(response, "{\"error\":\"offset must be an integer.\"}", 400);
            return;
        }
        if (limit < 1 || limit > 100 || offset < 0) {
            sendJson(response, "{\"error\":\"limit must be 1-100 and offset must be non-negative.\"}", 400);
            return;
        }

        std::string body = "{\"totalUsers\":" + std::to_string(dataset.totalUsers)
            + ",\"limit\":" + std::to_string(limit)
            + ",\"offset\":" + std::to_string(offset) + ",\"users\":[";
        int end = offset + limit;
        if (end > dataset.totalUsers) {
            end = dataset.totalUsers;
        }
        for (int i = offset; i < end; i++) {
            if (i > offset) {
                body += ",";
            }
            body += "{\"userId\":" + std::to_string(dataset.userIds[i])
                + ",\"friendCount\":" + std::to_string(dataset.friendCounts[i]) + "}";
        }
        body += "]}";
        sendJson(response, body);
    });

    server.Get("/api/users/search", [&dataset](const httplib::Request& request, httplib::Response& response) {
        if (!dataset.loaded) {
            sendJson(response, "{\"error\":\"Dataset is not loaded.\"}", 503);
            return;
        }
        if (!request.has_param("id")) {
            sendJson(response, "{\"error\":\"id is required.\"}", 400);
            return;
        }

        int userId;
        if (!parseInteger(request.get_param_value("id"), userId)) {
            sendJson(response, "{\"error\":\"id must be an integer.\"}", 400);
            return;
        }

        SearchResult result = searchUser(dataset, userId);
        if (!result.algorithmsAgree) {
            sendJson(response, "{\"error\":\"Binary Search results did not agree.\"}", 500);
            return;
        }

        std::string body = "{\"userId\":" + std::to_string(result.userId)
            + ",\"found\":" + boolJson(result.found)
            + ",\"iterativeIndex\":" + std::to_string(result.iterativeIndex)
            + ",\"recursiveIndex\":" + std::to_string(result.recursiveIndex)
            + ",\"iterativeNanoseconds\":" + std::to_string(result.iterativeNanoseconds)
            + ",\"recursiveNanoseconds\":" + std::to_string(result.recursiveNanoseconds);
        if (result.found) {
            body += ",\"friendCount\":" + std::to_string(result.friendCount);
        }
        body += "}";
        sendJson(response, body);
    });

    server.Get("/api/benchmark", [&dataset](const httplib::Request& request, httplib::Response& response) {
        if (!dataset.loaded) {
            sendJson(response, "{\"error\":\"Dataset is not loaded.\"}", 503);
            return;
        }

        bool hasInputSizes = request.has_param("inputSizes");
        bool hasTarget = request.has_param("target");
        if (hasInputSizes != hasTarget) {
            sendJson(response, "{\"error\":\"inputSizes and target are required together.\"}", 400);
            return;
        }

        if (hasInputSizes) {
            int inputSizes[MAX_CONFIGURED_BENCHMARK_SIZES]{};
            int inputSizeCount = 0;
            if (!parseInputSizes(request.get_param_value("inputSizes"), inputSizes, inputSizeCount)) {
                sendJson(response, "{\"error\":\"inputSizes must be one or more comma-separated integers.\"}", 400);
                return;
            }
            for (int i = 0; i < inputSizeCount; i++) {
                if (inputSizes[i] < 1 || inputSizes[i] > dataset.totalUsers) {
                    sendJson(response, "{\"error\":\"Each input size must be between 1 and the loaded dataset size.\"}", 400);
                    return;
                }
            }

            int target;
            if (!parseInteger(request.get_param_value("target"), target)) {
                sendJson(response, "{\"error\":\"target must be an integer.\"}", 400);
                return;
            }
            int repetitions = 1000;
            if (request.has_param("repetitions")
                && !parseInteger(request.get_param_value("repetitions"), repetitions)) {
                sendJson(response, "{\"error\":\"repetitions must be an integer.\"}", 400);
                return;
            }
            if (repetitions < 1 || repetitions > 1000000) {
                sendJson(response, "{\"error\":\"repetitions must be between 1 and 1000000.\"}", 400);
                return;
            }

            ConfiguredBenchmarkResults results = runConfiguredBenchmark(
                dataset, inputSizes, inputSizeCount, target, repetitions);
            if (!results.valid) {
                sendJson(response, "{\"error\":\"Benchmark could not verify matching search results.\"}", 500);
                return;
            }

            std::string body = "{\"success\":true,\"datasetSize\":" + std::to_string(dataset.totalUsers)
                + ",\"target\":" + std::to_string(target)
                + ",\"unit\":\"nanoseconds\",\"repetitions\":" + std::to_string(repetitions)
                + ",\"results\":[";
            for (int i = 0; i < results.count; i++) {
                if (i > 0) body += ",";
                const ConfiguredBenchmarkItem& item = results.items[i];
                std::string faster = "equal";
                if (item.iterativeAverageNanoseconds < item.recursiveAverageNanoseconds) faster = "iterative";
                if (item.recursiveAverageNanoseconds < item.iterativeAverageNanoseconds) faster = "recursive";
                body += "{\"inputSize\":" + std::to_string(item.inputSize)
                    + ",\"target\":" + std::to_string(item.target)
                    + ",\"searchStatus\":\"" + (item.found ? "successful" : "unsuccessful")
                    + "\",\"iterative\":{\"found\":" + boolJson(item.found)
                    + ",\"index\":" + std::to_string(item.iterativeIndex)
                    + ",\"averageTime\":" + std::to_string(item.iterativeAverageNanoseconds)
                    + "},\"recursive\":{\"found\":" + boolJson(item.found)
                    + ",\"index\":" + std::to_string(item.recursiveIndex)
                    + ",\"averageTime\":" + std::to_string(item.recursiveAverageNanoseconds)
                    + "},\"fasterAlgorithm\":\"" + faster + "\"}";
            }
            body += "]}";
            sendJson(response, body);
            return;
        }

        BenchmarkResults results = runBenchmark(dataset);
        if (!results.valid) {
            sendJson(response, "{\"error\":\"Benchmark could not verify matching search results.\"}", 500);
            return;
        }

        std::string body = "{\"unit\":\"nanoseconds\",\"results\":[";
        for (int i = 0; i < results.count; i++) {
            if (i > 0) {
                body += ",";
            }
            const BenchmarkItem& item = results.items[i];
            body += "{\"inputSize\":" + std::to_string(item.inputSize)
                + ",\"iterativeAverageNanoseconds\":"
                + std::to_string(item.iterativeAverageNanoseconds)
                + ",\"recursiveAverageNanoseconds\":"
                + std::to_string(item.recursiveAverageNanoseconds) + "}";
        }
        body += "]}";
        sendJson(response, body);
    });

    server.set_error_handler([](const httplib::Request&, httplib::Response& response) {
        if (response.status == 404) {
            sendJson(response, "{\"error\":\"Endpoint not found.\"}", 404);
        } else {
            addCorsHeaders(response);
        }
    });

    server.listen("localhost", 8080);
}
