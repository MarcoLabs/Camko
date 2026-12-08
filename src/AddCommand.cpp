#include "AddCommand.h"
#include "CommandError.h"
#include "Utils/General.h"

CommandError AddCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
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
