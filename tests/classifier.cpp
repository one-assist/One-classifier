#include <iomanip>
#include "../include/classifier.hpp"

void test_data_trainer() {
    const TrainingResult result = data_trainer();
    const vector<TrainingSample>& data = result.training_data;

    cout << "Training samples: " << data.size() << endl;
    cout << "Classes: " << result.id_to_label.size() << endl;

    for (size_t sample_index = 0; sample_index < data.size(); ++sample_index) {
        const TrainingSample& sample = data[sample_index];

        cout << "\nSample #" << sample_index + 1 << endl;
        cout << "  Class ID: " << sample.id_class << endl;
        cout << "  TF-IDF vector (" << sample.values.size() << " values): [";

        cout << fixed << setprecision(4);
        for (size_t value_index = 0; value_index < sample.values.size(); ++value_index) {
            if (value_index > 0) {
                cout << ", ";
            }
            cout << sample.values[value_index];
        }

        cout << "]" << endl;
    }
}

void test_initialize_weights(){
    TrainingResult result = data_trainer();
    vector<double> scores = initialize_weights(result.training_data, result.id_to_label, result.sample);

    cout << "\nTest Initialize Weights \n" << endl;
    for(int i = 0; i < result.id_to_label.size(); i++){
        cout << result.id_to_label[i] << ":" << scores[i] << endl;
    }
}

void test_softmax(){
    TrainingResult result = data_trainer();
    vector<double> scores = initialize_weights(result.training_data, result.id_to_label, result.sample);
    vector<double> probability = softmax(scores);
    double sum = 0.0;
    
    cout << "\nTest SoftMax \n" << endl;
    for(int i = 0; i < result.id_to_label.size(); i++){
        cout << result.id_to_label[i] << ":" << probability[i] << endl;
        sum += probability[i];
    }

    cout << "\nSum of probabilities: " << sum << endl;
}

void test_loss(){
    TrainingResult result = data_trainer();
    vector<double> scores = initialize_weights(result.training_data, result.id_to_label, result.sample);
    vector<double> probability = softmax(scores);
    cout << "\nTest Loss \n" << endl;
    
    for(int correct_label = result.sample.id_class; correct_label >= 0; correct_label--){
        double loss_value = loss(probability, correct_label);
        cout << "Correct label: " << correct_label << endl;
        cout << "Loss value: " << loss_value << endl;
    }
}

void  test_error_intention(){
    TrainingResult result = data_trainer();
    vector<double> scores = initialize_weights(result.training_data, result.id_to_label, result.sample);
    vector<double> probability = softmax(scores);

    cout << "\nTest Error Intention \n" << endl;

    for(int i = 0; i < result.id_to_label.size(); i++){
        vector<double> error = error_intention(probability, i);
        cout << "Correct label: " << i << endl;
        cout << "Error value: " << error[i] << endl;
    }
}

int main() {
    cout << "=== classifier: start ===" << endl;
    test_data_trainer();
    test_initialize_weights();
    test_softmax();
    test_loss();
    test_error_intention();
    cout << "\n=== classifier: passed ===" << endl;
    return 0;
}