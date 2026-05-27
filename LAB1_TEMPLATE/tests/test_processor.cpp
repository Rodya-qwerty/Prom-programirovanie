#include <gtest/gtest.h>
#include "data_processor.h"

TEST(ProcessorTest, EmptyLine) {
    ProcessResult res = process_line("");
    EXPECT_EQ(res.word_count, 0);
    EXPECT_EQ(res.char_count, 0);
    EXPECT_TRUE(res.longest_word.empty());
}

TEST(ProcessorTest, SingleWord) {
    ProcessResult res = process_line("Hello");
    EXPECT_EQ(res.word_count, 1);
    EXPECT_EQ(res.char_count, 5);
    EXPECT_EQ(res.longest_word, "Hello");
}

TEST(ProcessorTest, MultipleWords) {
    ProcessResult res = process_line("C++ programming is fun");
    EXPECT_EQ(res.word_count, 4);
    EXPECT_EQ(res.char_count, 22);
    EXPECT_EQ(res.longest_word, "programming");
}

TEST(ProcessorTest, LeadingTrailingSpaces) {
    ProcessResult res = process_line("   leading and trailing   ");
    EXPECT_EQ(res.word_count, 3);
    EXPECT_EQ(res.char_count, 26);
    EXPECT_EQ(res.longest_word, "trailing"); 
}

TEST(ProcessorTest, MultipleSpacesBetweenWords) {
    ProcessResult res = process_line("word1   word2    word67");
    EXPECT_EQ(res.word_count, 3);
    EXPECT_EQ(res.char_count, 23);
    EXPECT_EQ(res.longest_word, "word67");
}


TEST(ProcessorTest, OnlySpaces) {
    ProcessResult res = process_line("     ");
    EXPECT_EQ(res.word_count, 0);
    EXPECT_EQ(res.char_count, 5);
    EXPECT_TRUE(res.longest_word.empty());
}