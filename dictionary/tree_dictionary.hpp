#pragma once

#include "idictionary.hpp"
#include "../BST/binary_tree/binary_search_tree.hpp"

#include <string>

template <typename TKey, typename TValue>
class TreeDictionary : public IDictionary<TKey, TValue> {
private:
    BinarySearchTree<TKey, TValue> tree_;

public:
    void Add(const TKey& key, const TValue& value) override;
    TValue* Find(const TKey& key) override;
    void Set(const TKey& key, const TValue& value) override;
    bool Contains(const TKey& key) const override;
    size_t GetCount() const override;
    void Clear() override;
    std::string GetName() const override;
    size_t GetHeight() const;
};

#include "tree_dictionary.tpp"