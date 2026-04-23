#ifndef WORD_COUNT_H
#define WORD_COUNT_H

#include <string>


// Record the number of occurrences for a particular word.

struct WordCountPair
{
	std::string word;
	int         count{ 0 };
};


// A class to record the number of occurrences of each unique word.

class WordCount
{
public:				// member functions intended to be used by clients of this class

	WordCount();	// constructor

	int  addWord(std::string& word);
	void displayUniqueWords() const;
	std::string getWord(int index) const;
	int getCount(int index) const;
	int getNumWords() const;


private:			// member functions not intended to be used by clients of this class

	void convertWord(std::string& word) const;
	int lookupWord(const std::string& word) const;

private:			// data members should always have private scope

	static const int MAX_UNIQUE_WORDS{ 100 };		 // maximum number of words allowed
	WordCountPair    m_word_table[MAX_UNIQUE_WORDS]; // table of unique words and their counts
	int              m_num_unique_words{ 0 };		 // current number of words stored
};

#endif // WORD_COUNT_H
