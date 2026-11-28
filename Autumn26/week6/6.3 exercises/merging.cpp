#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>

using namespace std;

void merge_vectors_int(const vector<int>& v1, const vector<int>& v2, vector<int>& merged) {
    int i = 0, j = 0;

    while (i < v1.size() && j < v2.size()) {
        if (v1[i] < v2[j]) {
            merged.push_back(v1[i]);
            i++;
            // cout << "i: " << i << endl;
        } else {
            merged.push_back(v2[j]);
            j++;

            // cout << "j: " << j << endl;
        }
    }
    if ( i >= v1.size() && j < v2.size()) {
        while (j < v2.size()) {
            merged.push_back(v2[j]);
            j++;
        }
    } else if (i < v1.size() && j >= v2.size()) {
        while (i < v1.size()) {
            merged.push_back(v1[i]);
            i++;
        }
    }
    return;
}

int main() {
    vector<int> v1;
    vector<int> v2;
    vector<int> out;

    vector<int> expected_output;

    v1 = {1, 3, 5, 6};
    v2 = {4, 6, 10};
    expected_output = {1, 3, 4, 5, 6, 6, 10};

    merge_vectors_int(v1, v2, out);

    // for(int i : out){
    //     cout << i << " ";
    // }
    // cout << endl;

    if(out == expected_output){ // we can compare the content of vectors (at least in some cases)
        cout << "passed" << endl;
    }
    else{
        cout << "not passed" << endl;
    }

}