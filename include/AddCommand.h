#pragma once

#include "Command.h"
#include "CommandError.h"
#include <expected>
#include <string>
#include <vector>

class AddCommand : public Command
{
public:
	CommandError Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags) override;
	std::string Name() const override;

private:
	enum class AddOption
	{
		Header,
		Source,
		Class
	};
	
	static std::expected<AddOption, CommandError> GetOptionType(std::string_view optionString);
	
	static CommandError ValidatePaths(const std::span<const std::string>& args);
};
