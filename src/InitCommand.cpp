#include "InitCommand.h"
#include "BuildCommand.h"
#include "CommandError.h"
#include "Defaults.h"
#include "Utils/Clangd.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include "Utils/OutputSupress.h"
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <optional>

static std::optional<std::ofstream> CreateFile(const std::filesystem::path& filePath);

CommandError InitCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	UTILS_RETURN_ERROR_IF(args.size() > 1, "Too many arguments");

	std::string projectRootDir{};

	if (! args.empty())
	{
		projectRootDir += args[0];

		UTILS_RETURN_ERROR_IF(std::filesystem::exists(projectRootDir), std::format("Folder {} already exists", projectRootDir));
	}
	else
	{
		projectRootDir = ".";
	}

	std::filesystem::path projectPath{};

	projectPath /= projectRootDir;

	UTILS_EVALUATE_COMMAND_ERROR(InitializeEmptyProject(projectPath));

	UTILS_EVALUATE_COMMAND_ERROR(FillConfigAndMainFile(projectPath));

	UTILS_EVALUATE_COMMAND_ERROR(AddGitIgnoreFile(projectPath));

	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateClangdFile(projectPath, config));

	CommandError result{};
	
	utils::SuppressOutput([&]
	{
		const auto camkoDir = projectPath / ".camko";
		const auto buildDir = utils::GetBuildFolderPath(projectRootDir, config.buildConfig.buildSystem);

		BuildCommand::ConstructCMakeLists(projectPath, config);

		result = BuildCommand::ConfigureProject(config, camkoDir, buildDir, ranWithCustomFlags);
	});

	UTILS_EVALUATE_COMMAND_ERROR(result);

	std::cout << "Successfully initialized new project under " << std::filesystem::canonical(projectPath).string() << std::endl;

	return CommandError::NoError;
}

std::string InitCommand::Name() const
{
	return "init";
}

CommandError InitCommand::InitializeEmptyProject(const std::filesystem::path& projectPath)
{
	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(projectPath / ".camko"));

	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(projectPath / ".camko" / "build"));

	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(projectPath / ".camko" / "deps"));

	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(projectPath / "include"));

	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(projectPath / "src"));

	return CommandError::NoError;
}

CommandError InitCommand::FillConfigAndMainFile(const std::filesystem::path& projectPath)
{
	auto configTomlFile = CreateFile(projectPath / defaults::kConfigFileName);
	if (configTomlFile)
	{
		UTILS_RETURN_ERROR_IF(! configTomlFile->is_open(), "Could not create the camko config file");

		*configTomlFile << defaults::kDefaultConfigToml;
		(*configTomlFile).close();
	}

	auto mainFile = CreateFile(projectPath / "src/main.cpp");
	if (mainFile)
	{
		UTILS_RETURN_ERROR_IF(! mainFile->is_open(), "Could not create /src/main.cpp file");

		*mainFile << defaults::kDefaultMainCpp;
		(*mainFile).close();
	}

	return CommandError::NoError;
}

CommandError InitCommand::AddGitIgnoreFile(const std::filesystem::path& projectPath)
{
	std::ofstream gitIgnoreFile(projectPath / ".gitignore");
	UTILS_RETURN_ERROR_IF(! gitIgnoreFile, "Could not create .gitignore file");

	gitIgnoreFile << defaults::kDefaultGitIgnore;
	gitIgnoreFile.close();

	return CommandError::NoError;
}

std::optional<std::ofstream> CreateFile(const std::filesystem::path& filePath)
{
	if (std::filesystem::exists(filePath))
	{
		return {};
	}

	return std::ofstream(filePath);
}
