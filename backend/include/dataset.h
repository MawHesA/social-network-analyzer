#ifndef DATASET_H
#define DATASET_H

#include <string>

const int MAX_USERS = 10000;

struct Dataset {
    int userIds[MAX_USERS];
    int friendCounts[MAX_USERS];
    int totalUsers;
    int totalEdges;
    bool loaded;
    std::string errorMessage;
};

void initializeDataset(Dataset& dataset);
bool loadDataset(Dataset& dataset, const std::string& filename);
void insertionSort(int userIds[], int friendCounts[], int size);

#endif
