#pragma once

#include "../BST/types/person.hpp"
#include "../containers/array_sequence/array_sequence.hpp"

#include <random>

enum class GenerationOrder {
    Random,
    Ascending,
    Descending
};

class PersonGenerator {
private:
    std::mt19937 generator_;
    time_t MakeBirthDate(int age);
public:
    PersonGenerator();
    ArraySequence<Person> Generate(
        size_t count,
        int min_age,
        int max_age,
        GenerationOrder order
    );
};
