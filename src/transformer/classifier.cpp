#include "../include/classifier.hpp"
#include <unordered_map>

vector<TrainingSample> data_trainer(){
    const json DATASET = read_dataset();
    const unordered_map<string, int> vocabulary = dataset_map();
    vector<double> idf = calculate_idf(vocabulary);
    
    unordered_map<string, int> label_to_id;
    vector <string> id_to_label;
    TrainingSample sample;
    vector<TrainingSample> training_data;
    
    int label_id = 0;

    for(auto it = DATASET.begin(); it != DATASET.end(); ++it){
        label_to_id[it.key()] = label_id;
        id_to_label.push_back(it.key());
        
        for(const string& str: it.value()){
            sample.values = tf_idf(vocabulary, str, idf);
            sample.id_class = label_id;
            training_data.push_back(sample);
        }

        label_id++;
    }

    return training_data;
}