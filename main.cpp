#include <iostream>
#include <fstream>
#include <string>
#include "WordCount.h"
using namespace std;

int main()
{
    string fileName;
    cout << "Enter file name (without .txt): ";
    cin >> fileName;

    fileName += ".txt";

    ifstream inputFile(fileName);

    if (!inputFile.is_open())
    {
        cout << "Error: could not open file." << endl;
        return 1;
    }

    WordCount wc;
    string word;

    while (inputFile >> word)
    {
        wc.addWord(word);
    }

    inputFile.close();

    wc.displayUniqueWords();

    return 0;
}