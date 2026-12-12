#include "TestCommand.h"
#include "Artifacts.h"
#include "CommandError.h"
#include "CommandRegistry.h"
#include "Utils/Macros.h"
#include <format>
#include <iostream>
#include <string>
#include <vector>

CommandError TestCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	UTILS_RETURN_ERROR_IF(! config.testsConfig.enableTests, "Tests are not enable in the config file");
	
	const auto& commands = CommandRegistry::Instance();

	UTILS_EVALUATE_COMMAND_ERROR((commands.Find("build")->Execute(config, args, ranWithCustomFlags)));

	auto artifacts = GetArtifactsByBuildType(config.buildConfig.type);
	UTILS_EVALUATE_STD_EXPECTED(artifacts);

	std::cout << "\n\n";

	std::string command = std::format("\"{}\"", artifacts->testsExecutable.string());
	UTILS_RETURN_ERROR_IF(std::system(command.c_str()) != 0, "Errors occured");

	return CommandError::NoError;
}

std::string TestCommand::Name() const
{
	return "test";
}