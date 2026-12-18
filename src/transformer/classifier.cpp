#include "../include/classifier.hpp"
#include <unordered_map>

unordered_map<string, int> intentions_id(){
    const json DATASET = read_dataset();
    unordered_map<string, int> label_to_id;
    vector <string> id_to_label;
    
    int label_id = 0;

    for(auto it = DATASET.begin(); it != DATASET.end(); ++it){
        label_to_id[it.key()] = label_id;
        id_to_label.push_back(it.key());
        
        for(const string& str: it.value()){
            int i = 0;
            bool true_insert = sentences.insert({str, i}).second;

            if(true_insert){
                i++;
            }
        }
        
        if(true_insert){
            idx++;
        }
    }

    return intentions, sentences;
}