#include "person_generator.hpp"

#include <ctime>
#include <random>
#include <stdexcept>
#include <string>

PersonGenerator::PersonGenerator() : generator_(std::random_device{}()) {}

time_t PersonGenerator::MakeBirthDate(int age) {
    time_t now = std::time(nullptr);
    std::tm* current_ptr = std::localtime(&now);
    if (current_ptr == nullptr) {
        throw std::runtime_error("Cannot get current date");
    }
    std::tm current = *current_ptr;
    int year = current.tm_year + 1900 - age;
    unsigned month = current.tm_mon + 1;
    unsigned day = current.tm_mday;
    auto days_from_civil = [](int y, unsigned m, unsigned d) {
        y -= m <= 2;
        int era = (y >= 0 ? y : y - 399) / 400;
        unsigned yoe = y - era * 400;
        unsigned doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
        unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + int(doe) - 719468;
    };
    long long days = days_from_civil(year, month, day);
    long long seconds =
        days * 86400LL +
        current.tm_hour * 3600LL +
        current.tm_min * 60LL +
        current.tm_sec;
    return static_cast<time_t>(seconds);
}

ArraySequence<Person> PersonGenerator::Generate(
    size_t count,
    int min_age,
    int max_age,
    GenerationOrder order
) {
    if (min_age < 0 || max_age < min_age) {
        throw std::invalid_argument("Invalid age range");
    }
    std::uniform_int_distribution<int> distribution(
        min_age, max_age
    );
    ArraySequence<int> ages;
    for (size_t i = 0; i < count; i++) {
        ages.PushBack(distribution(generator_));
    }
    ArraySequence<Person> people;
    size_t id = 1;
    auto add_person = [&](int age) {
        std::string number = std::to_string(id);
        people.PushBack(Person(
            PersonID(id),
            "Name" + number,
            "",
            "Surname" + number,
            MakeBirthDate(age)
        ));
        id++;
    };
    if (order == GenerationOrder::Random) {
        for (size_t i = 0; i < ages.GetLength(); i++) {
            add_person(ages.Get(i));
        }
    } else {
        ArraySequence<size_t> frequencies;
        for (int age = min_age; ; age++) {
            frequencies.PushBack(0);
            if (age == max_age) {
                break;
            }
        }
        for (size_t i = 0; i < ages.GetLength(); i++) {
            size_t index = size_t(ages.Get(i) - min_age);
            frequencies.Set(
                index,
                frequencies.Get(index) + 1
            );
        }
        if (order == GenerationOrder::Ascending) {
            for (size_t i = 0; i < frequencies.GetLength(); i++) {
                int age = min_age + int(i);
                for (size_t j = 0; j < frequencies.Get(i); j++) {
                    add_person(age);
                }
            }
        } else {
            for (size_t i = frequencies.GetLength(); i > 0; i--) {
                int age = min_age + int(i - 1);
                for (size_t j = 0; j < frequencies.Get(i - 1); j++) {
                    add_person(age);
                }
            }
        }
    }
    return people;
}