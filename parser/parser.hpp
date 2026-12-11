#pragma once

#include <filesystem>
#include <vector>

#include "../settings.hpp"

namespace lexer {
class TokenStream;
}

namespace key_multitude {

std::vector<Command> parse(const std::filesystem::path& path);
std::vector<Command> parse(lexer::TokenStream& tokens);

} // namespace key_multitude
