#include <iostream>
#include <string>
#include <vector>

// for std::pair
#include <utility>

using namespace std;

bool is_palindrome(const string& s){
    string normalized;
    for (char c : s) {
        if (c != ' ') {
            normalized += c;
        }
    }

    size_t left = 0;
    size_t right = normalized.size();
    while (left < right) {
        if (normalized[left] != normalized[right - 1]) {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

int main(){

    vector<pair<string, bool>> test_cases = 
    {
        {"a man a plan a canal panama", true}, 
        {"a man plan a canal panama", false},
        {"a toyota", true},
        {"never odd or even", true},
        {"never even or odd", false}
    };

    for(size_t i = 0; i < test_cases.size(); i++){
        // each variable of type std::pair has two fields called first and second

        bool test = is_palindrome(test_cases[i].first);

        if(test == test_cases[i].second){
            cout << "passed" << endl;
        }
        else{
            cout << "FAILED" << endl;
            cout << test_cases[i].first << endl;
            cout << "expected: " << test_cases[i].second << endl;
            cout << "got: " << test << endl;
        }
    }
}