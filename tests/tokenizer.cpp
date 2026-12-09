#include <cstdlib>
#include "../include/tokenizer.hpp"

void test_text_correction() {
    string input = "Hello, World! This is a test,124.";
    vector<string> expected_output = {"hello", "world", "this", "is", "a", "test", "124"};
    
    vector<string> output = text_correction(input);


    cout << "output: ";
    for (const auto& word : output) {
        cout << word << " ";
    }
    cout << endl;
    
    if (output != expected_output) {
        cerr << "Unexpected tokenizer output" << endl;
        exit(EXIT_FAILURE);
    }
}

int main() {
    cout << "=== tokenizer ===" << endl;
    test_text_correction();
    cout << "=== tokenizer: passed ===" << endl;
    return 0;
    
}