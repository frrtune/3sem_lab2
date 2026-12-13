#pragma once

#include <stdexcept>
#include "sequential_dictionary.hpp"

template <typename TKey, typename TValue>
void SequentialDictionary<TKey, TValue>::Add(
    const TKey& key,
    const TValue& value
) {
    if (Contains(key)) {
        throw std::invalid_argument("Key already exists");
    }

    pairs_.PushBack({key, value});
}

template <typename TKey, typename TValue>
TValue* SequentialDictionary<TKey, TValue>::Find(const TKey& key) {
    for (size_t i = 0; i < pairs_.GetLength(); i++) {
        Pair<TKey, TValue>& pair = pairs_.GetRef(i);

        if (pair.key == key) {
            return &pair.value;
        }
    }

    return nullptr;
}

template <typename TKey, typename TValue>
void SequentialDictionary<TKey, TValue>::Set(
    const TKey& key,
    const TValue& value
) {
    TValue* found = Find(key);

    if (found == nullptr) {
        throw std::out_of_range("Key not found");
    }

    *found = value;
}

template <typename TKey, typename TValue>
bool SequentialDictionary<TKey, TValue>::Contains(const TKey& key) const {
    for (size_t i = 0; i < pairs_.GetLength(); i++) {
        if (pairs_.Get(i).key == key) {
            return true;
        }
    }

    return false;
}

template <typename TKey, typename TValue>
size_t SequentialDictionary<TKey, TValue>::GetCount() const {
    return pairs_.GetLength();
}

template <typename TKey, typename TValue>
void SequentialDictionary<TKey, TValue>::Clear() {
    pairs_ = ArraySequence<Pair<TKey, TValue>>();
}

template <typename TKey, typename TValue>
std::string SequentialDictionary<TKey, TValue>::GetName() const {
    return "SequentialDictionary";
}
