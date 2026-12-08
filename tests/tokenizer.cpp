#include "../include/tokenizer.hpp"

void test_text_correction() {
    string input = "Hello, World! This is a test,124.";
    vector<string> expected_output = {"hello", "world", "this", "is", "a", "test", "124"};
    
    vector<string> output = text_correction(input);

    //if you want to see the output of the test, run .build/run_tests
    cout << "output: ";
    for (const auto& word : output) {
        cout << word << " ";
    }
    cout << endl;
    
    assert(output == expected_output);
}

int main() {
    test_text_correction();
    cout << "All tests passed!" << endl;
    return 0;
    
}