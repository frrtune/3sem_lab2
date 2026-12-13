#include "age_histogram.hpp"

#include <stdexcept>

AgeHistogram::AgeHistogram(const AgeGrouping& grouping, IDictionary<size_t, GroupStatistics>& dictionary)
    : grouping_(grouping), dictionary_(dictionary) {
    dictionary_.Clear();
}

void AgeHistogram::AddAge(int age) {
    size_t index = grouping_.GetGroupIndex(age);
    GroupStatistics* statistics = dictionary_.Find(index);
    if (statistics == nullptr) {
        dictionary_.Add(index, GroupStatistics());
        statistics = dictionary_.Find(index);
    }
    statistics->AddAge(age);
}

void AgeHistogram::AddPerson(const Person& person) {
    AddAge(person.GetAge());
}

const GroupStatistics* AgeHistogram::GetStatistics(size_t index) const {
    if (index >= grouping_.GetGroupCount()) {
        throw std::out_of_range("Group index is out of range");
    }
    return dictionary_.Find(index);
}

size_t AgeHistogram::GetGroupCount() const {
    return grouping_.GetGroupCount();
}

void AgeHistogram::Clear() {
    dictionary_.Clear();
}