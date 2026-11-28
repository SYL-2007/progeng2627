#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>

using namespace std;

int main() {
    ifstream textFile;
    textFile.open("text.txt");

    ifstream wordsFile;
    wordsFile.open("words.txt");

    if(!textFile.is_open() || !wordsFile.is_open()) {
        cout << "error opening file" << endl;
        return EXIT_FAILURE;
    }

    string temp;
    vector<string> words;
    vector<int> counts;

    while(wordsFile >> temp) {
        words.push_back(temp);
    }

    for(const string& word : words) {
        int count = 0;
        while(textFile >> temp) {
            if(temp == word) {
                count++;
            }
        }
        counts.push_back(count);
        textFile.clear();
        textFile.seekg(0, ios::beg);
    }


    ofstream outputFile;
    outputFile.open("output.txt");

    if(!outputFile.is_open()) {
        cout << "error opening output file" << endl;
        return EXIT_FAILURE;
    }

    for(int i = 0; i < words.size(); i++) {
        outputFile << words[i] << ": " << counts[i] << endl;
    }


}

// learn how to do this with unordered_map.