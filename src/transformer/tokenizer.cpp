#include "../../include/tokenizer.hpp"

vector<string> text_correction(string text){
    //The function converts the string to lowercase from beginning to end. 
    //It begins overwriting the "text" variable from the start.
    transform(text.begin(), text.end(), text.begin(), [](unsigned char c){
        if (ispunct(c)) {
            return ' '; // Replace punctuation with space
        }
        
        char chtr = tolower(c); 
        return chtr; //return the lowercase character
    });
    
    string word;
    vector<string> buffer;
    stringstream sentence(text);
    
    //split the string in a buffer of words
    while(sentence >> word){
        if (!word.empty() && ispunct(word.back())) {
            word.pop_back(); // Remove punctuation from the end of the word
        }
        buffer.push_back(word);
    }

    return buffer;
}

json read_dataset(){
    ifstream json_file("src/dataset/dataset.json");

    if(!json_file.is_open()){
        cout << "Failed to open file" << endl;
    }

    json dataset;
    json_file >> dataset;
    json_file.close(); 

    return dataset;
}