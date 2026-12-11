#include "parser.hpp"

#include <cstddef>
#include <file.h>
#include <functional>
#include <lexer/lexer.h>
#include <lexer/token_stream.h>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace key_multitude {
namespace {

int readKey(lexer::TokenStream& tokens, const std::string& message) {
    const auto& token = tokens.peekToken();
    const auto key = tokens.expectInt(message);
    if (!std::in_range<int>(key)) {
        tokens.failAtToken(token, "Key is out of range for int");
    }
    return static_cast<int>(key);
}

Command parseInsertKey(lexer::TokenStream& tokens) {
    return InsertKey{readKey(tokens, "Expected a key after k")};
}

Command parseCountInRange(lexer::TokenStream& tokens) {
    const auto left = readKey(tokens, "Expected the left range boundary");
    const auto& rightToken = tokens.peekToken();
    const auto right = readKey(tokens, "Expected the right range boundary");
    if (left > right) {
        tokens.failAtToken(rightToken,
                           "Right boundary must be at least the left boundary");
    }
    return CountInRange{left, right};
}

Command parseFindKthSmallest(lexer::TokenStream& tokens) {
    const auto& rankToken = tokens.peekToken();
    const auto rank = tokens.expectInt("Expected a rank after m");
    if (rank <= 0 || !std::in_range<std::size_t>(rank)) {
        tokens.failAtToken(rankToken,
                           "Expected a positive rank in range for size_t");
    }
    return FindKthSmallest{static_cast<std::size_t>(rank)};
}

Command parseCountLessThan(lexer::TokenStream& tokens) {
    return CountLessThan{readKey(tokens, "Expected a key after n")};
}

using ParseCommand = std::function<Command(lexer::TokenStream&)>;

} // namespace

std::vector<Command> parse(const std::filesystem::path& path) {
    lexer::Lexer input(generalFunctions::readFile(path), path);
    auto tokens = input.tokenize();
    return parse(tokens);
}

std::vector<Command> parse(lexer::TokenStream& tokens) {
    static const std::unordered_map<std::string_view, ParseCommand> parsers{
        {"k", parseInsertKey},
        {"q", parseCountInRange},
        {"m", parseFindKthSmallest},
        {"n", parseCountLessThan},
    };

    std::vector<Command> commands;
    while (!tokens.atEnd()) {
        const auto& commandToken = tokens.peekToken();
        const auto& command = tokens.expectIdent("Expected a command");
        const auto parser = parsers.find(command);
        if (parser == parsers.end()) {
            tokens.failAtToken(commandToken, "Unknown command: " + command);
        }
        commands.emplace_back(parser->second(tokens));
    }

    return commands;
}

} // namespace key_multitude
