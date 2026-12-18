#include "../include/classifier.hpp"

void test_intentions_id(){
    unordered_map<string, int> intentions, sentences = intentions_id();
    
    vector<pair<string, int>> entries(intentions.begin(), intentions.end());
    sort(entries.begin(), entries.end());

    vector<pair<string, int>> entries_str(sentences.begin(), sentences.begin());
    
    cout << "Output of intentions_id:" << endl;
    for (const auto& pair : entries) {
        cout << pair.first << ": " << pair.second << endl;
    }

    for (const auto& pair: sentences){
        cout << pair.first << endl;
    }

}
int main() {
    cout << "=== classifier ===" << endl;
    test_intentions_id();
    cout << "=== classifier: passed ===" << endl;
    return 0;
}