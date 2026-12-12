#include "Command.h"
#include "CommandError.h"
#include "CommandRegistry.h"
#include "Config.h"

CommandError Command::Run(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	if (args.size() >= 1 && (args[0] == "--help" || args[0] == "-h"))
	{
		return this->PrintHelp(config);
	}

	return this->Execute(config, args, ranWithCustomFlags);
}

CommandError Command::PrintHelp(const Config& config)
{
	const auto& commands = CommandRegistry::Instance();

	return commands.Find("help")->Execute(config, { this->Name() }, false);
}