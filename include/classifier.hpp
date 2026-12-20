#include <unordered_map>
#include "../include/vectorizer.hpp"

struct TrainingSample{
    vector<double> values; // TF-IDF values
    int id_class; //OPEN_APP, CLOSE_APP, ADD_TASK...
};

vector<TrainingSample> data_trainer();