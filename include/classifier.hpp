#include "../include/vectorizer.hpp"

struct TrainingSample {
    vector<double> values; // TF-IDF values
    int id_class; // OPEN_APP, CLOSE_APP, ADD_TASK...
};

struct TrainingResult {
    vector<TrainingSample> training_data;
    vector<string> id_to_label;
    TrainingSample sample;
};

TrainingResult data_trainer();
vector<double> initialize_weights(
    const vector<TrainingSample>& training_data, 
    const vector<string>& id_to_label,
    const TrainingSample sample
);
vector<double> softmax(const vector<double>& scores);
double loss(const vector<double>& proba, int correct_label);
vector<double> error_intention(const vector<double>& proba, int correct_label);
