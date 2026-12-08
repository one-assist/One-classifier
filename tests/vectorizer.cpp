#include "../include/vectorizer.hpp"

void test_dataset_map() {
    unordered_map<string, int> output = dataset_map();
    
    // Print the output for debugging
    cout << "Output of dataset_map():\n";
    for (const auto& pair : output) {
        cout << pair.first << ": " << pair.second << endl;
    }
}

int main() {
    test_dataset_map();
    cout << "Test completed!" << endl;
    return 0;
}