#include <unordered_map>
#include "../include/vectorizer.hpp"

struct TraningSample{
    vector<double> values; // TF-IDF values
    int id_class; //OPEN_APP, CLOSE_APP, ADD_TASK...
};

unordered_map<string, int> intentions_id();