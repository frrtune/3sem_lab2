#pragma once

#include "idictionary.hpp"
#include "../containers/array_sequence/array_sequence.hpp"
#include <string>

template <typename TKey, typename TValue>
struct Pair {
    TKey key;
    TValue value;
};

template <typename TKey, typename TValue>
class SequentialDictionary : public IDictionary<TKey, TValue> {
private:
    ArraySequence<Pair<TKey, TValue>> pairs_;
public:
    void Add(const TKey& key, const TValue& value) override;
    TValue* Find(const TKey& key) override;
    void Set(const TKey& key, const TValue& value) override;
    bool Contains(const TKey& key) const override;
    size_t GetCount() const override;
    void Clear() override;
    std::string GetName() const override;
};

#include "sequential_dictionary.tpp"