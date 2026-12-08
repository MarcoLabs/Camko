#include "AddCommand.h"
#include "CommandError.h"
#include "Utils/General.h"
#include <expected>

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

	
	
	return CommandError{true, "No errors occured"};
}

std::string AddCommand::Name() const
{
	return "add";
}

std::expected<AddCommand::AddOption, CommandError> AddCommand::GetOptionType(const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return std::unexpected(CommandError{false, "Not enough arguments"});
	}

	if (args[0] == "header")
	{
		return AddOption::Header;
	}
	else if (args[0] == "source")
	{
		return AddOption::Source;
	}
	else if (args[0] == "class")
	{
		return AddOption::Class;
	}
	else
	{
		return std::unexpected(CommandError{false, "Unrecognized add option"});
	}
}
