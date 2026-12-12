#include "RunCommand.h"
#include "Artifacts.h"
#include "CommandError.h"
#include "CommandRegistry.h"
#include "Utils/Macros.h"
#include <expected>
#include <filesystem>
#include <iostream>

CommandError RunCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	const auto& commands = CommandRegistry::Instance();

	UTILS_EVALUATE_COMMAND_ERROR((commands.Find("build")->Execute(config, args, ranWithCustomFlags)));

	auto artifacts = GetArtifactsByBuildType(config.buildConfig.type);
	UTILS_EVALUATE_STD_EXPECTED(artifacts);
	
	std::string runArguments = ConstructRunArguments(args);

	std::cout << "\n\n";

	std::string command = std::format("\"{}\" {}", artifacts->mainExecutable.string(), runArguments);

	UTILS_RETURN_ERROR_IF(std::system(command.c_str()) != 0, "Errors occured");

	return CommandError::NoError;
}

std::string RunCommand::Name() const
{
	return "run";
}

std::string RunCommand::ConstructRunArguments(const std::vector<std::string>& args)
{
	std::string argsString{};

	for (size_t i = 0; i < args.size(); i++)
	{
		argsString += args[i];
		argsString.push_back(' ');
	}

	return argsString;
}
