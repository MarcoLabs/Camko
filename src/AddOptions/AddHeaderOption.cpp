#include "AddOptions/AddHeaderOption.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include "marco/utils/FileUtils.h"

CommandError AddHeaderOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	std::string filename = std::format("{}.h", optionName);

	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / filename);

	UTILS_RETURN_ERROR_IF(std::filesystem::exists(headerFilePath), std::format("Could not create header file. {} already exists", headerFilePath.string()));
	
	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(headerFilePath.parent_path()));
	
	Marco::WriteFile(headerFilePath, R"(#pragma once
)");

	return CommandError{true, "No errors occured"};
}
