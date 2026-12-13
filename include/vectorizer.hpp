#include <unordered_map>
#include "../include/tokenizer.hpp"

unordered_map<string, int> dataset_map();
vector<vector<string>> model_trainer();
vector<double> tf_calculation(const unordered_map<string, int>& term_fr, const string& text);
vector<double> calculate_idf(const unordered_map<string, int>& vocabulary);
vector<double> tf_idf(const unordered_map<string, int>& vocabulary, const string& text, const vector<double>& idf);