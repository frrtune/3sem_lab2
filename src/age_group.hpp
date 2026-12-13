#pragma once
#include <cstddef>

class AgeGroup {
private:
    int lower_;
    int upper_;
public:
    AgeGroup(int lower, int upper);
    int GetLower() const;
    int GetUpper() const;
    bool Contains(int age) const;
    bool operator<(const AgeGroup& other) const;
    bool operator==(const AgeGroup& other) const;
};

class AgeGrouping {
private:
    int min_age_;
    int max_age_;
    int width_;
public:
    static constexpr int MAX_AGE = 150;
    static constexpr size_t MAX_GROUPS = 1000;
    AgeGrouping(int min_age, int max_age, int width);
    int GetMinAge() const;
    int GetMaxAge() const;
    int GetWidth() const;
    size_t GetGroupCount() const;
    size_t GetGroupIndex(int age) const;
    AgeGroup GetGroup(size_t index) const;
};
