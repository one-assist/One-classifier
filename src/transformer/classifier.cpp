#include "../include/classifier.hpp"

unordered_map<string, int> intentions_id(){
    const json DATASET = read_dataset();
    unordered_map<string, int> intentions;
    int idx = 0;

    for(const auto& [class_name, references] : DATASET.items()){
        bool true_insert = intentions.insert({class_name, idx}).second;

        if(true_insert){
            idx++;
        }
    }

    return intentions;
}