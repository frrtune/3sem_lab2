#pragma once

#include <cstddef>
#include <optional>
#include <string>

class GroupStatistics {
private:
    size_t count_ = 0;
    long long sum_ = 0;
    int min_age_ = 0;
    int max_age_ = 0;
public:
    void AddAge(int age);
    size_t GetCount() const;
    long long GetSum() const;
    std::optional<int> GetMin() const;
    std::optional<int> GetMax() const;
    std::optional<double> GetMean() const;
    bool operator==(const GroupStatistics& other) const;
    std::string ToString() const;
};
