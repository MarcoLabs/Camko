#include "AddOptions/AddHeaderOption.h"
#include "Utils/General.h"
#include "marco/utils/FileUtils.h"

CommandError AddHeaderOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	std::string filename = std::format("{}.h", optionName);

	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / filename);
	
	if (! std::filesystem::exists(headerFilePath))
	{
		CommandError result = utils::CreateDirectories(headerFilePath.parent_path());
		if (! result.valid)
		{
			return result;
		}
	}
	else
	{
		return CommandError{false, std::format("Could not create header file. {} already exists", headerFilePath.string())};
	}
	
	Marco::WriteFile(headerFilePath, R"(#pragma once
)");

	return CommandError{true, "No errors occured"};
}
