#include <gtest/gtest.h>

#include "../src/age_group.hpp"
#include "../src/group_statistics.hpp"
#include "../src/age_histogram.hpp"
#include "../src/person_generator.hpp"
#include "../dictionary/sequential_dictionary.hpp"
#include "../dictionary/tree_dictionary.hpp"
#include "../dictionary/rb_tree_dictionary.hpp"

TEST(AgeGroupingTest, Boundaries) {
    AgeGrouping grouping(18, 60, 10);
    EXPECT_EQ(grouping.GetGroupCount(), 5);
    EXPECT_EQ(grouping.GetGroupIndex(18), 0);
    EXPECT_EQ(grouping.GetGroupIndex(27), 0);
    EXPECT_EQ(grouping.GetGroupIndex(28), 1);
    EXPECT_EQ(grouping.GetGroupIndex(58), 4);
    EXPECT_EQ(grouping.GetGroupIndex(60), 4);
    EXPECT_ANY_THROW(grouping.GetGroupIndex(17));
    EXPECT_ANY_THROW(grouping.GetGroupIndex(61));
}

TEST(GroupStatisticsTest, Empty) {
    GroupStatistics statistics;
    EXPECT_EQ(statistics.GetCount(), 0);
    EXPECT_EQ(statistics.GetSum(), 0);
    EXPECT_FALSE(statistics.GetMin().has_value());
    EXPECT_FALSE(statistics.GetMax().has_value());
    EXPECT_FALSE(statistics.GetMean().has_value());
}

TEST(GroupStatisticsTest, AddAge) {
    GroupStatistics statistics;
    statistics.AddAge(20);
    statistics.AddAge(25);
    statistics.AddAge(30);
    EXPECT_EQ(statistics.GetCount(), 3);
    EXPECT_EQ(statistics.GetSum(), 75);
    EXPECT_EQ(statistics.GetMin().value(), 20);
    EXPECT_EQ(statistics.GetMax().value(), 30);
    EXPECT_DOUBLE_EQ(statistics.GetMean().value(), 25.0);
}

void CheckDictionary(IDictionary<int, int>& dictionary) {
    EXPECT_EQ(dictionary.GetCount(), 0);
    dictionary.Add(2, 20);
    dictionary.Add(1, 10);
    dictionary.Add(3, 30);
    EXPECT_EQ(dictionary.GetCount(), 3);
    EXPECT_TRUE(dictionary.Contains(2));
    EXPECT_FALSE(dictionary.Contains(4));
    ASSERT_NE(dictionary.Find(2), nullptr);
    EXPECT_EQ(*dictionary.Find(2), 20);
    EXPECT_EQ(dictionary.Find(4), nullptr);
    dictionary.Set(2, 200);
    EXPECT_EQ(*dictionary.Find(2), 200);
    EXPECT_ANY_THROW(dictionary.Add(2, 100));
    EXPECT_ANY_THROW(dictionary.Set(4, 40));
    dictionary.Clear();
    EXPECT_EQ(dictionary.GetCount(), 0);
    EXPECT_FALSE(dictionary.Contains(2));
}

TEST(DictionaryTest, BasicOperations) {
    SequentialDictionary<int, int> sequential;
    TreeDictionary<int, int> tree;
    RBTreeDictionary<int, int> rb_tree;
    CheckDictionary(sequential);
    CheckDictionary(tree);
    CheckDictionary(rb_tree);
}

void CheckHistogram(
    IDictionary<size_t, GroupStatistics>& dictionary
) {
    AgeGrouping grouping(18, 60, 10);
    AgeHistogram histogram(grouping, dictionary);
    histogram.AddAge(18);
    histogram.AddAge(20);
    histogram.AddAge(27);
    histogram.AddAge(28);
    histogram.AddAge(35);
    histogram.AddAge(60);
    EXPECT_EQ(histogram.GetGroupCount(), 5);
    const GroupStatistics* first = histogram.GetStatistics(0);
    const GroupStatistics* second = histogram.GetStatistics(1);
    const GroupStatistics* last = histogram.GetStatistics(4);
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_NE(last, nullptr);
    EXPECT_EQ(first->GetCount(), 3);
    EXPECT_EQ(first->GetMin().value(), 18);
    EXPECT_EQ(first->GetMax().value(), 27);
    EXPECT_DOUBLE_EQ(first->GetMean().value(), 65.0 / 3);
    EXPECT_EQ(second->GetCount(), 2);
    EXPECT_DOUBLE_EQ(second->GetMean().value(), 31.5);
    EXPECT_EQ(last->GetCount(), 1);
    EXPECT_DOUBLE_EQ(last->GetMean().value(), 60.0);
    EXPECT_EQ(histogram.GetStatistics(2), nullptr);
    EXPECT_EQ(histogram.GetStatistics(3), nullptr);
}

TEST(AgeHistogramTest, Build) {
    SequentialDictionary<size_t, GroupStatistics> sequential;
    TreeDictionary<size_t, GroupStatistics> tree;
    RBTreeDictionary<size_t, GroupStatistics> rb_tree;
    CheckHistogram(sequential);
    CheckHistogram(tree);
    CheckHistogram(rb_tree);
}

TEST(PersonGeneratorTest, Generate) {
    PersonGenerator generator;
    GenerationOrder orders[] = {
        GenerationOrder::Random,
        GenerationOrder::Ascending,
        GenerationOrder::Descending
    };
    for (GenerationOrder order : orders) {
        ArraySequence<Person> people =
            generator.Generate(100, 18, 60, order);
        ASSERT_EQ(people.GetLength(), 100);
        for (size_t i = 0; i < people.GetLength(); i++) {
            int age = people.Get(i).GetAge();
            EXPECT_GE(age, 18);
            EXPECT_LE(age, 60);
            if (i > 0) {
                int previous = people.Get(i - 1).GetAge();
                if (order == GenerationOrder::Ascending) {
                    EXPECT_LE(previous, age);
                }
                if (order == GenerationOrder::Descending) {
                    EXPECT_GE(previous, age);
                }
            }
        }
    }
    ArraySequence<Person> oldest = generator.Generate(
        1, 60, 60, GenerationOrder::Random
    );
    ASSERT_EQ(oldest.GetLength(), 1);
    EXPECT_EQ(oldest.Get(0).GetAge(), 60);
}