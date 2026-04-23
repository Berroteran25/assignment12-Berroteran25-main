#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "WordCount.h"

// Test constructor
TEST_CASE("WordCount starts empty")
{
    WordCount wc;
    REQUIRE(wc.getNumWords() == 0);
}

// Test adding one word
TEST_CASE("addWord adds a new word")
{
    WordCount wc;
    std::string word = "hello";

    int index = wc.addWord(word);

    REQUIRE(index == 0);
    REQUIRE(wc.getNumWords() == 1);
    REQUIRE(wc.getWord(0) == "hello");
    REQUIRE(wc.getCount(0) == 1);
}

// Test duplicate words increment count
TEST_CASE("addWord increments count for duplicates")
{
    WordCount wc;
    std::string word1 = "hello";
    std::string word2 = "hello";

    wc.addWord(word1);
    int index = wc.addWord(word2);

    REQUIRE(index == 0);
    REQUIRE(wc.getNumWords() == 1);
    REQUIRE(wc.getCount(0) == 2);
}

// Test uppercase conversion
TEST_CASE("addWord converts uppercase to lowercase")
{
    WordCount wc;
    std::string word = "HELLO";

    wc.addWord(word);

    REQUIRE(wc.getWord(0) == "hello");
    REQUIRE(wc.getCount(0) == 1);
}

// Test punctuation removal
TEST_CASE("addWord removes punctuation")
{
    WordCount wc;
    std::string word = "hello!!!";

    wc.addWord(word);

    REQUIRE(wc.getWord(0) == "hello");
    REQUIRE(wc.getCount(0) == 1);
}

// Test combined normalization (case + punctuation)
TEST_CASE("addWord normalizes word before storing")
{
    WordCount wc;
    std::string word1 = "Hello";
    std::string word2 = "HELLO!!!";

    wc.addWord(word1);
    wc.addWord(word2);

    REQUIRE(wc.getNumWords() == 1);
    REQUIRE(wc.getWord(0) == "hello");
    REQUIRE(wc.getCount(0) == 2);
}

// Test lookupWord indirectly via addWord behavior
TEST_CASE("addWord finds existing normalized word")
{
    WordCount wc;
    std::string word1 = "test";
    std::string word2 = "TEST!!!";

    wc.addWord(word1);
    int index = wc.addWord(word2);

    REQUIRE(index == 0);
    REQUIRE(wc.getCount(0) == 2);
}

// Test empty string
TEST_CASE("addWord rejects empty string")
{
    WordCount wc;
    std::string word = "";

    int index = wc.addWord(word);

    REQUIRE(index == -1);
    REQUIRE(wc.getNumWords() == 0);
}

// Test punctuation-only string
TEST_CASE("addWord rejects punctuation-only string")
{
    WordCount wc;
    std::string word = "!!!";

    int index = wc.addWord(word);

    REQUIRE(index == -1);
    REQUIRE(wc.getNumWords() == 0);
}