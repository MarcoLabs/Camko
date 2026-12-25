#include "UpdateCommand.h"
#include "BuildCommand.h"
#include "CommandError.h"
#include "Config.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include <filesystem>
#include <string>
#include <vector>

CommandError UpdateCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	UTILS_RETURN_ERROR_IF(! args.empty(), "Too many arguments");
	
	auto projectRoot = utils::GetCamkoProjectRootDirectory();
	UTILS_EVALUATE_STD_EXPECTED(projectRoot);

	std::filesystem::path dependenciesFolder = utils::GetDependenciesFolderPath(*projectRoot);

	UTILS_EVALUATE_COMMAND_ERROR(utils::RemoveDirectories(dependenciesFolder, std::vector<std::string>{kConstantDependencies.begin(), kConstantDependencies.end()}));
	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(dependenciesFolder));

	std::filesystem::path buildDir = utils::GetBuildFolderPath(*projectRoot, config.buildConfig.buildSystem);

	BuildCommand::ConstructCMakeLists(*projectRoot, config);
	
	UTILS_EVALUATE_COMMAND_ERROR(BuildCommand::BuildProject(config, *projectRoot, ranWithCustomFlags));

	return CommandError::NoError;
}

std::string UpdateCommand::Name() const
{
	return "update";
}
