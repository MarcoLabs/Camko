#include "AddCommand.h"
#include "CommandError.h"
#include "Utils/General.h"
#include <expected>
#include <format>
#include <span>
#include <string_view>

CommandError AddCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	if (args.size() < 2)
	{
		return CommandError{false, "Not enough arguments"};
	}
	
	auto projectRoot = utils::GetCamkoProjectRootDirectory();
	if (! projectRoot.has_value())
	{
		return projectRoot.error();
	}

	auto option = GetOptionType(args[0]);
	if (! option.has_value())
	{
		return option.error();
	}

	CommandError result = ValidatePaths(std::span<const std::string>(args).subspan(1));
	
	return CommandError{true, "No errors occured"};
}

std::string AddCommand::Name() const
{
	return "add";
}

std::expected<AddCommand::AddOption, CommandError> AddCommand::GetOptionType(std::string_view optionString)
{
	if (optionString == "header")
	{
		return AddOption::Header;
	}
	else if (optionString == "source")
	{
		return AddOption::Source;
	}
	else if (optionString == "class")
	{
		return AddOption::Class;
	}
	else
	{
		return std::unexpected(CommandError{false, "Unrecognized add option"});
	}
}

CommandError AddCommand::ValidatePaths(const std::span<const std::string>& paths)
{
	for (const auto& path : paths)
	{
		if (path.find("..") == std::string::npos)
		{
			return CommandError{false, std::format("Path {} must not include any instance of \"..\"", path)};
		}
	}

	return CommandError{true, "No errors occured"};
}
