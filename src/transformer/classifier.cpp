#include "../include/vectorizer.hpp"
#include <unordered_map>

struct TraningSample{
    vector<double> values; // TF-IDF values
    int id_class; //OPEN_APP, CLOSE_APP, ADD_TASK...
};

unordered_map<string, int> intentions_id(){
    const json DATASET = read_dataset();
    unordered_map<string, int> intentions;
    int idx = 0;

    for(const auto& references : DATASET){
        bool true_insert = intentions.insert({references, idx}).second;

        if(true_insert){
            idx++;
        }
    }

    return intentions;
}