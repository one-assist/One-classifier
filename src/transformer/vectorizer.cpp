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

bool is_trained(const string& word, const unordered_map<string, int>& string_id){
    return string_id.find(word) != string_id.end();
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

/* 
void frequency(vector<string>& buffer, const unordered_map<string, int>& vec_model){
    unordered_map<string, int> term_fr; 
    for(const string& text: buffer){
        //selects only words that already exist in the vocabulary, discarding unknown words.
        if(is_trained(text, vec_model)){
            term_fr[text]++;
        }
    }

    for(auto it = term_fr.begin(); it != term_fr.end(); it++){
        cout << it->first << ":" << it->second << endl;
        double tf = tf_calculation(term_fr, it-> second);
    }
}
*/