#include "../../include/vectorizer.hpp"
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <algorithm>

const json DATASET = read_dataset();

//Iterates through the words in the JSON file's values, 
//storing each word and its respective position in an unordered_map.
unordered_map<string, int> dataset_map(){
    unordered_map<string, int> string_id; //word, id
    int idx = 0;
    
    
    for(const auto& references : DATASET){
        for(const string& str: references){

            vector<string> buffer = text_correction(str);

            for(const string& word: buffer){
                //insert returns a pair, the second element is true if the insertion was successful
                bool true_insert = string_id.insert({word, idx}).second; 

                if(true_insert){
                    idx++;
                }
            }
        }    

    }
    return string_id;
}

vector<double> calculate_idf(const unordered_map<string, int>& vocabulary){
    vector<double> idf_values(vocabulary.size());
    int document_count = 0;

    for(const auto& references : DATASET){
        for(const string& sentence : references){
            (void) sentence;
            ++document_count;
        }
    }

    for(const auto& [word, id] : vocabulary){
        int documents_with_word = 0;

        for(const auto& references : DATASET){
            for(const string& sentence : references){
                vector<string> words = text_correction(sentence);
                //Verify if the word is present in the current string, and if so, 
                //increment the count of documents containing that word.
                if(find(words.begin(), words.end(), word) != words.end()){
                    ++documents_with_word;
                    break;
                }
            }
        }
        
        idf_values[id] = log(
            (1.0 + document_count) / (1.0 + documents_with_word)
        ) + 1.0;
    }

    return idf_values;
}

vector<double> tf_calculation(const unordered_map<string, int>& vocabulary, const string& text){
    vector<double> tf(vocabulary.size(), 0.0);
    int total_words = 0;
    vector<string> buffer = text_correction(text);

    for(const string& word: buffer){
        if(auto it = vocabulary.find(word); it != vocabulary.end()){
            tf[it->second] += 1.0;
        }
        
        total_words++;
    }

    for(double& value: tf){
        value /= total_words;
    }

    return tf;
}

vector<double> tf_idf(
    const unordered_map<string, int>& vocabulary, 
    const string& text,
    const vector<double>& idf
    ){
        
    vector<double> tf = tf_calculation(vocabulary, text);
    vector<double> tf_idf(vocabulary.size());
   
    for(int i = 0; i < vocabulary.size(); i++){
        tf_idf[i] = tf[i] * idf[i];
    }

    return tf_idf;
}