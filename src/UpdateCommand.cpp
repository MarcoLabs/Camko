#include "UpdateCommand.h"
#include "CommandError.h"
#include "Config.h"
#include <string>
#include <vector>

CommandError UpdateCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{

}

std::string UpdateCommand::Name() const
{
	return "update";
}
