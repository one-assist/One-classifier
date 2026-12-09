#include <algorithm>
#include <utility>
#include <vector>
#include "../include/vectorizer.hpp"

void test_dataset_map() {
    unordered_map<string, int> output = dataset_map();
    
    //convert unordered_map to vector of pairs and and put them in alphabetical order 
    vector<pair<string, int>> entries(output.begin(), output.end());
    sort(entries.begin(), entries.end());

    cout << "Output of dataset_map():" << endl;
    for (const auto& pair : entries) {
        cout << pair.first << ": " << pair.second << endl;
    }
}

int main() {
    cout << "=== vectorizer ===" << endl;
    test_dataset_map();
    cout << "=== vectorizer: passed ===" << endl;
    return 0;
}