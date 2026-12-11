#include <cstdlib>
#include <exception>
#include <iostream>
#include <variant>

#include "backends/AVLTreeBackend.hpp"
#include "keyMultitude.hpp"
#include "parser/parser.hpp"

namespace key_multitude {
namespace {

template <KeyMultitudeBackend Backend>
struct CommandExecutor {
    KeyMultitude<Backend>& keys;
    std::ostream& out;

    void operator()(const InsertKey& op) const {
        keys.insertKey(op.key);
    }

    void operator()(const CountInRange& op) const {
        out << keys.countKeysInRange(op.left, op.right) << ' ';
    }

    void operator()(const FindKthSmallest& op) const {
        out << keys.findKthSmallestKey(op.rank) << ' ';
    }

    void operator()(const CountLessThan& op) const {
        out << keys.countKeysLessThan(op.key) << ' ';
    }
};

} // namespace
} // namespace key_multitude

int main(int argc, char* argv[]) {
    using namespace key_multitude;

    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input-file>\n";
        return EXIT_FAILURE;
    }

    try {
        const auto commands = key_multitude::parse(argv[1]);
        KeyMultitude<AVLTreeBackend> keys;
        const CommandExecutor execute{keys, std::cout};

        for (const auto& command : commands) {
            std::visit(execute, command);
        }

        std::cout << '\n';

    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
    catch (...) {
        std::cerr << "Unknown exception\n";
        return EXIT_FAILURE;
    }
}
