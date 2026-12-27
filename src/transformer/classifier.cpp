#include "../include/classifier.hpp"
#include <cmath>

TrainingResult data_trainer(){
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

    return {training_data, id_to_label, sample};
}

vector<double> initialize_weights(
    const vector<TrainingSample>& training_data, 
    const vector<string>& id_to_label,
    const TrainingSample sample
){
    
    if (training_data.empty() || id_to_label.empty()) {
        return {};
    }
    
    size_t n_features = sample.values.size();
    size_t n_id_class = id_to_label.size();
    
    //intentions in rows and vector of word weights in columns
    vector<vector<double>> weights(n_id_class, vector<double>(n_features, 0.0));
    vector<double> bias(n_id_class, 0.0);
    vector<double> scores(n_id_class, 0.0);
    
    for(int c = 0; c < n_id_class; c++){
        double sum = bias[c];
        
        for(int i = 0; i < n_features; i++){
            sum += weights[c][i] * sample.values[i];
        }
        scores[c] = sum;
    }
    
    return scores;
}

vector<double> softmax(const vector<double> scores){
    double max_score;
    double sum;
    vector<double> probability;

    for(int i = 1; i < scores.size(); i++){
        if(scores[i - 1] > scores[i]){
            max_score = scores[i - 1];
        } 

        sum += scores[i];
    }

    for(const double& score: scores){
        double expo = exp(score) - max_score;
        probability.push_back(expo/sum);
    }

    return probability;
}