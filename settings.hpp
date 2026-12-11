#pragma once

#include <cstddef>
#include <variant>

namespace key_multitude {

struct InsertKey {
    int key;
};

struct CountInRange {
    int left;
    int right;
};

struct FindKthSmallest {
    std::size_t rank;
};

struct CountLessThan {
    int key;
};

using Command =
    std::variant<InsertKey, CountInRange, FindKthSmallest, CountLessThan>;

} // namespace key_multitude
