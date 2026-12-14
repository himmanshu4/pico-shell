#pragma once

#include <string_view>
#include <vector>

namespace pico_shell::shell {

/**
 * @brief Command interface for the interactive Pico shell (Command Pattern).
 */
class ICommand {
public:
    virtual ~ICommand() = default;

    virtual std::string_view name() const = 0;
    virtual std::string_view description() const = 0;
    virtual void execute(const std::vector<std::string_view>& args) = 0;
};

} // namespace pico_shell::shell
