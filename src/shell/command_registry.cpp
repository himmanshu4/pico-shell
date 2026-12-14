#include "shell/command_registry.hpp"

#include <cstdio>
#include <vector>

namespace pico_shell::shell {

namespace {

std::vector<std::string_view> tokenize(std::string_view line) {
    std::vector<std::string_view> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t')) {
            ++i;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t') {
            ++i;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

} // namespace

void CommandRegistry::register_command(std::unique_ptr<ICommand> command) {
    commands_.push_back(std::move(command));
}

bool CommandRegistry::dispatch(std::string_view line) const {
    auto tokens = tokenize(line);
    if (tokens.empty()) {
        return true;
    }

    std::string_view name = tokens.front();
    for (const auto& cmd : commands_) {
        if (cmd->name() == name) {
            cmd->execute(tokens);
            return true;
        }
    }

    std::printf("Unknown command: '%.*s'. Type 'help' for a list of commands.\n",
                static_cast<int>(name.size()), name.data());
    return false;
}

} // namespace pico_shell::shell
