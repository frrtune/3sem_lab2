#pragma once

#include "age_group.hpp"
#include "group_statistics.hpp"
#include "../dictionary/idictionary.hpp"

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
    const GroupStatistics* GetStatistics(size_t index) const;
    size_t GetGroupCount() const;
    void Clear();
};