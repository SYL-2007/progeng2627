#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// argc is the number of command line arguments
// argv is an array of C-style strings
// we'll see what this means more in detail later on

int main(int argc, char* argv[]){

    for(int i = 0; i < argc; i++){
        cout << argv[i] << endl;
    }

    if (argc != 2) {
        cout << "Usage: ./demo filename" << endl;
        return 1;
    }

    ifstream file(argv[1]);

    if (!file.is_open()) {
        cout << "Unable to open file" << endl;
        return 1;
    }

    string line;

    while (getline(file, line)) {
        cout << line << endl;
    }

    return 0;

}