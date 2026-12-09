#include "dataset.h"

#include <iostream>

void runApiServer(Dataset& dataset);

int main() {
    Dataset dataset;
    const std::string datasetPath = "data/facebook_combined.txt";

    if (loadDataset(dataset, datasetPath)) {
        std::cout << "Dataset loaded: " << dataset.totalUsers << " users and "
                  << dataset.totalEdges << " friendship edges.\n";
    } else {
        std::cout << "Dataset not loaded: " << dataset.errorMessage << "\n";
    }

    std::cout << "Server running at http://localhost:8080\n";
    runApiServer(dataset);
    return 0;
}
