#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <algorithm>

using namespace std;

void translate(const vector<string>& fakeWords, const vector<string>& realWords, const vector<string>& inputWords, vector<string>& outputWords) {
    for(const auto& temp : inputWords) {   
        auto it = find(fakeWords.begin(), fakeWords.end(), temp);
        if(it != fakeWords.end()) {
            int index = distance(fakeWords.begin(), it);
            outputWords.push_back(realWords[index]);
        } else {
            outputWords.push_back(temp); 
        }
    }
}

int main() {
    ifstream inputFile;
    inputFile.open("input.txt");

    ifstream keyFile;
    keyFile.open("key.txt");

    if(!inputFile.is_open() || !keyFile.is_open()) {
        cout << "error opening file" << endl;
        return EXIT_FAILURE;
    }

    vector<string> fakeWords;
    vector<string> realWords;
    vector<string> inputWords;
    vector<string> outputWords;

    string temp;
    int i = 1;
    while(keyFile >> temp) {
        if(i % 2 == 1) {
            fakeWords.push_back(temp);
        } else {
            realWords.push_back(temp);
        }
        i++;
    }

    while(inputFile >> temp) {
        inputWords.push_back(temp);
    }

    inputFile.close();
    keyFile.close();

    translate(fakeWords, realWords, inputWords, outputWords);

    ofstream outputFile;
    outputFile.open("translated.txt");
    if(!outputFile.is_open()) {
        cout << "error opening file" << endl;
        return EXIT_FAILURE;
    }

    for (const auto&word : outputWords) {
        outputFile << word << " ";
    }

    outputFile.close();
    return EXIT_SUCCESS;
}
