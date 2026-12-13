#pragma once

#include <stdexcept>
#include "tree_dictionary.hpp"

template <typename TKey, typename TValue>
void TreeDictionary<TKey, TValue>::Add( const TKey& key, const TValue& value) {
    if (!tree_.Insert(key, value)) {
        throw std::invalid_argument("Key already exists");
    }
}

template <typename TKey, typename TValue>
TValue* TreeDictionary<TKey, TValue>::Find(const TKey& key) {
    return tree_.Find(key);
}

template <typename TKey, typename TValue>
void TreeDictionary<TKey, TValue>::Set(const TKey& key, const TValue& value) {
    TValue* found = Find(key);
    if (found == nullptr) {
        throw std::out_of_range("Key not found");
    }
    *found = value;
}

template <typename TKey, typename TValue>
bool TreeDictionary<TKey, TValue>::Contains(const TKey& key) const {
    return tree_.Contains(key);
}

template <typename TKey, typename TValue>
size_t TreeDictionary<TKey, TValue>::GetCount() const {
    return tree_.GetCount();
}

template <typename TKey, typename TValue>
void TreeDictionary<TKey, TValue>::Clear() {
    tree_.Clear();
}

template <typename TKey, typename TValue>
std::string TreeDictionary<TKey, TValue>::GetName() const {
    return "TreeDictionary";
}

template <typename TKey, typename TValue>
size_t TreeDictionary<TKey, TValue>::GetHeight() const {
    return tree_.GetHeight();
}