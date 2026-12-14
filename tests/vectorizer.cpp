#include <algorithm>
#include <utility>
#include <vector>
#include "../include/vectorizer.hpp"

void test_dataset_map() {
    unordered_map<string, int> output = dataset_map();
    
    //convert unordered_map to vector of pairs and and put them in alphabetical order 
    vector<pair<string, int>> entries(output.begin(), output.end());
    sort(entries.begin(), entries.end());

    cout << "Output of dataset_map():" << endl;
    for (const auto& pair : entries) {
        cout << pair.first << ": " << pair.second << endl;
    }
}

void test_calculate_idf() {
    unordered_map<string, int> vocabulary = dataset_map();
    vector<double> idf_values = calculate_idf(vocabulary);
    string result;

    cout << "\nOutput of calculate_idf():" << endl;
    for (int i = 0; i < idf_values.size(); ++i) {
        for (const auto& pair : vocabulary) {
            if (pair.second == i) { // Find the corresponding word for the IDF value
                result = pair.first;
                break;
            }
        }
        cout << "Word: " << result << ", IDF: " << idf_values[i] << endl;
    }
}

void test_tf_calculation() {
    string text = "i want to see my tasks";
    vector<double> tf_values = tf_calculation(dataset_map(), text);
    
    cout << "\nOutput of tf_calculation():" << endl;
    for (size_t i = 0; i < tf_values.size(); ++i) {
        cout << "TF value: " << tf_values[i] << endl;
    }
}

void test_tf_idf(){
    const string text = "i want to see my tasks";
    const vector<double> idf = calculate_idf(dataset_map());
    vector<double> tf_idf_values = tf_idf(dataset_map(), text, idf);

    cout << "\nOutput of tf_idf():" << endl;
    for (size_t i = 0; i < tf_idf_values.size(); ++i) {
        cout << "TF-IDF value: " << tf_idf_values[i] << endl;
    }
}

int main() {
    cout << "=== vectorizer ===" << endl;
    test_dataset_map();
    test_calculate_idf();
    test_tf_calculation();
    test_tf_idf();
    cout << "=== vectorizer: passed ===" << endl;
    return 0;
}