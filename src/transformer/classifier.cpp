#include "../include/classifier.hpp"
#include <algorithm>
#include <cmath>

//The data_trainer function processes the dataset to create training samples for a classifier.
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

//The initialize_weights function initializes the weights for each class based on the training data and a sample.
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

    //Calculate the scores for each class based on the weights and bias
    for(int c = 0; c < n_id_class; c++){
        double sum = bias[c];
        
        for(int i = 0; i < n_features; i++){
            sum += weights[c][i] * sample.values[i];
        }
        scores[c] = sum;
    }
    
    return scores;
}

//The softmax function converts a vector of scores into probabilities that sum to 1.
vector<double> softmax(const vector<double>& scores){
    if (scores.empty()) {
        return {};
    }

    const double max_score = *max_element(scores.begin(), scores.end());
    vector<double> probabilities(scores.size());
    double sum = 0.0;

    //Calculate the exponentials of the scores and their sum
    for (size_t i = 0; i < scores.size(); ++i) {
        probabilities[i] = exp(scores[i] - max_score);
        sum += probabilities[i];
    }

    if (sum == 0.0) {
        return vector<double>(scores.size(), 0.0);
    }

    for (double& probability : probabilities) {
        probability /= sum;
    }

    return probabilities;
}

//Function to calculate the loss based on the predicted probabilities and the correct label.
double loss(const vector<double>& proba, int correct_label){

    if (proba.empty() || correct_label < 0 || correct_label >= proba.size()) {
        return 0.0;
    }

    return log(proba[correct_label]) * (-1.0);
}

vector<double> error_intention(const vector<double>& proba, int correct_label){
    vector<double> error(proba.size(), 0.0);

    for(int i = 0; i < proba.size(); i++){
        if(i == correct_label){
            error[i] = proba[i] - 1.0;
        }
    }

    return error;
}