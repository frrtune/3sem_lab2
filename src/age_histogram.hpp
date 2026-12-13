#pragma once

#include "age_group.hpp"
#include "group_statistics.hpp"
#include "../dictionary/idictionary.hpp"
#include "../BST/types/person.hpp"

class AgeHistogram {
private:
    AgeGrouping grouping_;
    IDictionary<size_t, GroupStatistics>& dictionary_;
public:
    AgeHistogram(
        const AgeGrouping& grouping,
        IDictionary<size_t, GroupStatistics>& dictionary
    );
    void AddAge(int age);
    void AddPerson(const Person& person);
    const GroupStatistics* GetStatistics(size_t index) const;
    size_t GetGroupCount() const;
    void Clear();
};