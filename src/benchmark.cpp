#include "benchmark.hpp"

#include "../dictionary/sequential_dictionary.hpp"
#include "../dictionary/tree_dictionary.hpp"
#include "../dictionary/rb_tree_dictionary.hpp"

#include <chrono>
#include <stdexcept>

BenchmarkResult Benchmark::Measure(
    IDictionary<size_t, GroupStatistics>& dictionary,
    const ArraySequence<Person>& people,
    const AgeGrouping& grouping,
    size_t repeats
) {
    double total_time = 0.0;
    for (size_t i = 0; i < repeats; i++) {
        AgeHistogram histogram(grouping, dictionary);
        auto start = std::chrono::steady_clock::now();
        for (size_t j = 0; j < people.GetLength(); j++) {
            histogram.AddPerson(people.Get(j));
        }
        auto end = std::chrono::steady_clock::now();
        total_time += std::chrono::duration<double, std::milli>(end - start).count();
    }
    return {
        dictionary.GetName(),
        total_time / repeats,
        0
    };
}

ExperimentResult Benchmark::Run(
    size_t count,
    int min_age,
    int max_age,
    int group_width,
    GenerationOrder order,
    size_t repeats
) {
    if (repeats == 0) {
        throw std::invalid_argument("Invalid repeat count");
    }
    AgeGrouping grouping(min_age, max_age, group_width);
    ArraySequence<Person> people = generator_.Generate(count, min_age, max_age, order);
    SequentialDictionary<size_t, GroupStatistics> sequential;
    TreeDictionary<size_t, GroupStatistics> tree;
    RBTreeDictionary<size_t, GroupStatistics> rb_tree;
    BenchmarkResult sequential_result = Measure(
        sequential, people, grouping, repeats
    );
    BenchmarkResult tree_result = Measure(
        tree, people, grouping, repeats
    );
    BenchmarkResult rb_result = Measure(
        rb_tree, people, grouping, repeats
    );
    tree_result.height = tree.GetHeight();
    rb_result.height = rb_tree.GetHeight();
    return {
        count,
        grouping.GetGroupCount(),
        order,
        sequential_result,
        tree_result,
        rb_result
    };
}

ArraySequence<ExperimentResult> Benchmark::RunExperiment(ExperimentType type, size_t repeats) {
    ArraySequence<ExperimentResult> results;
    switch (type) {
        case ExperimentType::PeopleCount: {
            size_t counts[] = {1000, 10000, 100000};
            for (size_t count : counts) {
                results.PushBack(Run(count, 0, 99, 5, GenerationOrder::Random, repeats));
            }
            break;
        }
        case ExperimentType::GroupCount: {
            int widths[] = {20, 10, 5, 1};
            for (int width : widths) {
                results.PushBack(Run(
                    10000, 0, 99, width,
                    GenerationOrder::Random, repeats
                ));
            }
            break;
        }
        case ExperimentType::InsertionOrder: {
            GenerationOrder orders[] = {
                GenerationOrder::Random,
                GenerationOrder::Ascending,
                GenerationOrder::Descending
            };
            for (GenerationOrder order : orders) {
                results.PushBack(Run(10000, 0, 99, 1, order, repeats));
            }
            break;
        }
    }
    return results;
}