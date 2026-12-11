#pragma once

#include <cstddef>
#include <stdexcept>
#include <tree/avlTree.hpp>

namespace key_multitude {

template <class Backend>
class KeyMultitude;

class AVLTreeBackend {
    friend class KeyMultitude<AVLTreeBackend>;

    bool insertKey(int key) { return tree_.insert(key); }

    std::size_t size() const noexcept { return tree_.size(); }

    std::size_t countKeysLessThan(int key) const { return tree_.rank(key); }

    std::size_t countKeysInRange(int left, int right) const {
        if (left > right) {
            throw std::invalid_argument(
                "Left range boundary must not exceed right boundary");
        }
        return tree_.countKeysLessThanOrEqual(right) -
               tree_.countKeysLessThanOrEqual(left);
    }

    int getKeyBySortedIndex(std::size_t index) const { return tree_.select(index); }

    general_functions::AVLTree<int> tree_;
};

} // namespace key_multitude
