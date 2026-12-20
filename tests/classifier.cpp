#include <iomanip>
#include "../include/classifier.hpp"

void test_data_trainer() {
    const vector<TrainingSample> data = data_trainer();

    cout << "Training samples: " << data.size() << endl;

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

int main() {
    cout << "=== classifier: start ===" << endl;
    test_data_trainer();
    cout << "\n=== classifier: passed ===" << endl;
    return 0;
}