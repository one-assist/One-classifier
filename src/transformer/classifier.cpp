#include "../include/classifier.hpp"
#include <unordered_map>

vector<TrainingSample> data_trainer(){
    const json DATASET = read_dataset();
    unordered_map<string, int> label_to_id;
    vector <string> id_to_label;
    TrainingSample sample;
    vector<double> idf;
    vector<TrainingSample> training_data;
    
    int label_id = 0;

    for(auto it = DATASET.begin(); it != DATASET.end(); ++it){
        label_to_id[it.key()] = label_id;
        id_to_label.push_back(it.key());
        
        for(const string& str: it.value()){
            sample.values = tf_idf(DATASET, str, idf);
            sample.id_class = label_id;
            training_data.push_back(sample);
        }

        label_id++;
    }

    return training_data;
}