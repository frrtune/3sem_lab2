#include "group_statistics.hpp"

#include <sstream>

void GroupStatistics::AddAge(int age) {
    if (count_ == 0) {
        min_age_ = age;
        max_age_ = age;
    } else {
        if (age < min_age_) {
            min_age_ = age;
        }

        if (age > max_age_) {
            max_age_ = age;
        }
    }
    sum_ += age;
    ++count_;
}

size_t GroupStatistics::GetCount() const {
    return count_;
}

long long GroupStatistics::GetSum() const {
    return sum_;
}

std::optional<int> GroupStatistics::GetMin() const {
    if (count_ == 0) {
        return std::nullopt;
    }
    return min_age_;
}

std::optional<int> GroupStatistics::GetMax() const {
    if (count_ == 0) {
        return std::nullopt;
    }
    return max_age_;
}

std::optional<double> GroupStatistics::GetMean() const {
    if (count_ == 0) {
        return std::nullopt;
    }
    return static_cast<double>(sum_) / count_;
}

bool GroupStatistics::operator==(const GroupStatistics& other) const {
    if (count_ != other.count_ || sum_ != other.sum_) {
        return false;
    }
    if (count_ == 0) {
        return true;
    }
    return min_age_ == other.min_age_ && max_age_ == other.max_age_;
}

std::string GroupStatistics::ToString() const {
    std::ostringstream out;
    out << "Count: " << count_;
    if (count_ == 0) {
        out << ", Min: -, Max: -, Mean: -";
    } else {
        out << ", Min: " << min_age_
            << ", Max: " << max_age_
            << ", Mean: " << *GetMean();
    }
    return out.str();
}