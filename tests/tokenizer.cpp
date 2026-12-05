#import "../include/tokenizer.hpp"

void test_text_correction() {
    string input = "Hello, World! This is a test.";
    vector<string> expected_output = {"hello", "world", "this", "is", "a", "test"};
    
    vector<string> output = text_correction(input);
    
    assert(output == expected_output);
}