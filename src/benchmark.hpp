#pragma once

#include "age_histogram.hpp"
#include "person_generator.hpp"

#include <string>

enum class ExperimentType {
    PeopleCount,
    GroupCount,
    InsertionOrder
};

struct BenchmarkResult {
    std::string dictionary_name;
    double time_ms;
    size_t height;
};

struct ExperimentResult {
    size_t people_count;
    size_t group_count;
    GenerationOrder order;
    BenchmarkResult sequential;
    BenchmarkResult tree;
    BenchmarkResult rb_tree;
};

class Benchmark {
private:
    PersonGenerator generator_;

    BenchmarkResult Measure(
        IDictionary<size_t, GroupStatistics>& dictionary,
        const ArraySequence<Person>& people,
        const AgeGrouping& grouping,
        size_t repeats
    );

public:
    ExperimentResult Run(
        size_t count,
        int min_age,
        int max_age,
        int group_width,
        GenerationOrder order,
        size_t repeats = 5
    );

    ArraySequence<ExperimentResult> RunExperiment(
        ExperimentType type,
        size_t repeats = 5
    );
};