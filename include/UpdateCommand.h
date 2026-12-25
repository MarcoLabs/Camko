#pragma once

#include "Command.h"
#include "CommandError.h"
#include <array>
#include <string>
#include <string_view>
#include <vector>

class UpdateCommand : public Command
{
public:
	CommandError Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags) override;
	std::string Name() const override;

private:
	static constexpr std::array<std::string_view, 1> kConstantDependencies = {"googletest"};
};
