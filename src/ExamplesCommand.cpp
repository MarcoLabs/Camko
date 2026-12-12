#include "ExamplesCommand.h"
#include "Artifacts.h"
#include "CommandRegistry.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include <filesystem>
#include <iostream>

static bool IsExecutable(const std::filesystem::perms& permissions);

CommandError ExamplesCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	UTILS_RETURN_ERROR_IF(! config.examplesConfig.enableExamples, "Examples are not enabled in the config file");
	
	const auto& commands = CommandRegistry::Instance();

	UTILS_EVALUATE_COMMAND_ERROR(commands.Find("build")->Execute(config, args, ranWithCustomFlags));

	auto projectRoot = utils::GetCamkoProjectRootDirectory();
	UTILS_EVALUATE_STD_EXPECTED(projectRoot);

	auto artifacts = GetArtifactsByBuildType(config.buildConfig.type);
	UTILS_EVALUATE_STD_EXPECTED(artifacts);

	return RunAllExecutables(artifacts->examplesExecutables);
}

std::string ExamplesCommand::Name() const
{
	return "examples";
}

CommandError ExamplesCommand::RunAllExecutables(const std::vector<std::filesystem::path>& examples)
{
	for (const auto& executable : examples)
	{
		std::cout << std::endl;

#ifdef _WIN32
		if (executable.extension() != ".exe")
		{
			continue;
		}
#else
		auto permissions = std::filesystem::status(executable).permissions();
		if (! IsExecutable(permissions))
		{
			continue;
		}
#endif

		std::cout << "\033[32mRunning " << executable.filename().string() << " \033[0m" << std::endl;

		std::string command = "\"" + executable.string() + "\"";

		int errorCode = std::system(command.c_str());

		UTILS_RETURN_ERROR_IF(errorCode != 0, "Errors occured");
	}

	return CommandError::NoError;
}

bool IsExecutable(const std::filesystem::perms& permissions)
{
	return  (permissions & std::filesystem::perms::owner_exec)  != std::filesystem::perms::none ||
			(permissions & std::filesystem::perms::group_exec)  != std::filesystem::perms::none ||
			(permissions & std::filesystem::perms::others_exec) != std::filesystem::perms::none;
}
