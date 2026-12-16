#include "../src/transformer/classifier.cpp"

void test_intentions_id(){
    unordered_map<string, int> intentions = intentions_id();
    
    vector<pair<string, int>> entries(intentions.begin(), intentions.end());
    sort(entries.begin(), entries.end());

    cout << "Output of intentions_id:" << endl;
    for (const auto& pair : entries) {
        cout << pair.first << ": " << pair.second << endl;
    }
}
int main() {
    cout << "=== classifier ===" << endl;
    test_intentions_id();
    cout << "=== classifier: passed ===" << endl;
    return 0;
}