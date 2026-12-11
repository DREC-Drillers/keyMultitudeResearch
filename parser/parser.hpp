#pragma once

#include <cstddef>
#include <filesystem>
#include <variant>
#include <vector>

namespace lexer {
class TokenStream;
}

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
    std::variant<InsertKey, CountInRange, FindKthSmallest, CountLessThan>; // TODO в settings вынести

std::vector<Command> parse(const std::filesystem::path& path);
std::vector<Command> parse(lexer::TokenStream& tokens);

} // namespace key_multitude
