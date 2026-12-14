#pragma once

#include "shell/command.hpp"

#include <memory>
#include <string_view>
#include <vector>

namespace pico_shell::shell {

/**
 * @brief Stores and dispatches registered shell commands by name.
 */
class CommandRegistry {
public:
    void register_command(std::unique_ptr<ICommand> command);
    bool dispatch(std::string_view line) const;
    const std::vector<std::unique_ptr<ICommand>>& commands() const { return commands_; }

private:
    std::vector<std::unique_ptr<ICommand>> commands_;
};

} // namespace pico_shell::shell
