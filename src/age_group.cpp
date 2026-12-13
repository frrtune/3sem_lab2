#include "age_group.hpp"

#include <stdexcept>

AgeGroup::AgeGroup(int lower, int upper) : lower_(lower), upper_(upper) {
    if (lower < 0 || lower > upper) {
        throw std::invalid_argument("Invalid age group");
    }
}

int AgeGroup::GetLower() const {
    return lower_;
}

int AgeGroup::GetUpper() const {
    return upper_;
}

bool AgeGroup::Contains(int age) const {
    return age >= lower_ && age <= upper_;
}

bool AgeGroup::operator<(const AgeGroup& other) const {
    if (lower_ != other.lower_) {
        return lower_ < other.lower_;
    }
    return upper_ < other.upper_;
}

bool AgeGroup::operator==(const AgeGroup& other) const {
    return lower_ == other.lower_ && upper_ == other.upper_;
}

AgeGrouping::AgeGrouping(int min_age, int max_age, int width) : min_age_(min_age), max_age_(max_age), width_(width) {
    if (min_age < 0 || max_age > MAX_AGE ||
        min_age > max_age || width <= 0) {
        throw std::invalid_argument("Invalid grouping parameters");
    }
    if (GetGroupCount() > MAX_GROUPS) {
        throw std::invalid_argument("Too many age groups");
    }
}

int AgeGrouping::GetMinAge() const {
    return min_age_;
}

int AgeGrouping::GetMaxAge() const {
    return max_age_;
}

int AgeGrouping::GetWidth() const {
    return width_;
}

size_t AgeGrouping::GetGroupCount() const {
    return size_t(
        (max_age_ - min_age_) / width_ + 1
    );
}

size_t AgeGrouping::GetGroupIndex(int age) const {
    if (age < min_age_ || age > max_age_) {
        throw std::out_of_range("Age outside grouping range");
    }
    return size_t(
        (age - min_age_) / width_
    );
}

AgeGroup AgeGrouping::GetGroup(size_t index) const {
    if (index >= GetGroupCount()) {
        throw std::out_of_range("Invalid group index");
    }
    int lower = min_age_ + int(index) * width_;
    int upper = lower + width_ - 1;
    if (upper > max_age_) {
        upper = max_age_;
    }
    return AgeGroup(lower, upper);
}