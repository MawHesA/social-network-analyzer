#include "dataset.h"

#include <fstream>
#include <sstream>

void initializeDataset(Dataset& dataset) {
    dataset.totalUsers = 0;
    dataset.totalEdges = 0;
    dataset.loaded = false;
    dataset.errorMessage = "Dataset has not been loaded.";
}

static int findOrAddUser(Dataset& dataset, int userId) {
    bool found = false;
    int userIndex = -1;

    for (int i = 0; i < dataset.totalUsers; i++) {
        if (dataset.userIds[i] == userId) {
            found = true;
            userIndex = i;
            break;
        }
    }

    if (!found) {
        if (dataset.totalUsers >= MAX_USERS) {
            return -1;
        }

        userIndex = dataset.totalUsers;
        dataset.userIds[userIndex] = userId;
        dataset.friendCounts[userIndex] = 0;
        dataset.totalUsers++;
    }

    return userIndex;
}

void insertionSort(int userIds[], int friendCounts[], int size) {
    for (int i = 1; i < size; i++) {
        int keyId = userIds[i];
        int keyFriendCount = friendCounts[i];
        int j = i - 1;

        while (j >= 0 && userIds[j] > keyId) {
            userIds[j + 1] = userIds[j];
            friendCounts[j + 1] = friendCounts[j];
            j--;
        }

        userIds[j + 1] = keyId;
        friendCounts[j + 1] = keyFriendCount;
    }
}

bool loadDataset(Dataset& dataset, const std::string& filename) {
    initializeDataset(dataset);

    std::ifstream input(filename);
    if (!input.is_open()) {
        dataset.errorMessage = "Dataset file was not found: " + filename;
        return false;
    }

    std::string line;
    while (std::getline(input, line)) {
        std::istringstream lineStream(line);
        int firstUserId;
        int secondUserId;

        if (!(lineStream >> firstUserId >> secondUserId)) {
            continue;
        }

        int firstIndex = findOrAddUser(dataset, firstUserId);
        int secondIndex = findOrAddUser(dataset, secondUserId);

        if (firstIndex == -1 || secondIndex == -1) {
            initializeDataset(dataset);
            dataset.errorMessage = "Dataset exceeds the fixed user array capacity.";
            return false;
        }

        dataset.friendCounts[firstIndex]++;
        dataset.friendCounts[secondIndex]++;
        dataset.totalEdges++;
    }

    insertionSort(dataset.userIds, dataset.friendCounts, dataset.totalUsers);
    dataset.loaded = true;
    dataset.errorMessage = "";
    return true;
}
