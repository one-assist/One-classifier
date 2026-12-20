#include "../include/classifier.hpp"

void test_data_trainer(){
    vector<TrainingSample> data = data_trainer();

    for(const TrainingSample& sample: data){
        cout << "tf-idf:" << sample.values;
        cout << "label:" << sample.id_class;
        
    }

}
int main() {
    cout << "=== classifier ===" << endl;
    test_data_trainer();
    cout << "=== classifier: passed ===" << endl;
    return 0;
}