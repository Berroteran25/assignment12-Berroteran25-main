#include "WordCount.h"
#include <iostream>
#include <iomanip>
#include <cctype>

using namespace std;

// constructor
WordCount::WordCount()
{
    m_num_unique_words = 0;

    for (int i = 0; i < MAX_UNIQUE_WORDS; i++) {
        m_word_table[i].word = "";
        m_word_table[i].count = 0;
    }
}

// convert word to lowercase and remove punctuation
void WordCount::convertWord(string& word) const
{
    string cleanedWord = "";

    for (char ch : word) {
        if (!ispunct(static_cast<unsigned char>(ch))) {
            cleanedWord += static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
    }

    word = cleanedWord;
}

// find word in table, return index if found, otherwise -1
int WordCount::lookupWord(const string& word) const
{
    for (int i = 0; i < m_num_unique_words; i++) {
        if (m_word_table[i].word == word) {
            return i;
        }
    }

    return -1;
}

// add word to table or increase count if already present
int WordCount::addWord(string& word)
{
    convertWord(word);

    if (word.empty()) {
        return -1;
    }

    int index = lookupWord(word);

    if (index != -1) {
        m_word_table[index].count++;
        return index;
    }

    if (m_num_unique_words >= MAX_UNIQUE_WORDS) {
        return -1;
    }

    m_word_table[m_num_unique_words].word = word;
    m_word_table[m_num_unique_words].count = 1;
    m_num_unique_words++;

    return m_num_unique_words - 1;
}

// Write the current contents of the m_word_table to std::cout.
void WordCount::displayUniqueWords() const
{
    for (int i{ 0 }; i < m_num_unique_words; i++) {
        cout << left << setw(25) << m_word_table[i].word
             << right << setw(5) << m_word_table[i].count << endl;
    }
}

// return word at given index
string WordCount::getWord(int index) const
{
    return m_word_table[index].word;
}

// return count at given index
int WordCount::getCount(int index) const
{
    return m_word_table[index].count;
}

// return number of unique words stored
int WordCount::getNumWords() const
{
    return m_num_unique_words;
}