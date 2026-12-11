#include "AddOptions/AddSourceOption.h"
#include "AddOptions/AddHeaderOption.h"
#include "CommandError.h"
#include "Config.h"
#include "Utils/General.h"
#include "marco/utils/FileUtils.h"
#include <filesystem>
#include <string_view>

CommandError AddSourceOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	AddHeaderOption addHeaderOption{};
	
	CommandError result = addHeaderOption.Add(config, projectRoot, optionPath, optionName);
	if (! result.valid)
	{
		return result;
	}

	std::string sourceFilename = std::format("{}.cpp", optionName);
	std::filesystem::path sourceFilePath(projectRoot / config.buildConfig.sourceDirectory / optionPath / sourceFilename);

	if (! std::filesystem::exists(sourceFilePath))
	{
		CommandError result = utils::CreateDirectories(sourceFilePath.parent_path());
		if (! result.valid)
		{
			return result;
		}
	}
	else
	{
		return CommandError{false, std::format("Could not create source file. {} already exists", sourceFilePath.string())};
	}

	std::filesystem::path headerFilePath = (optionPath / std::format("{}.h", optionName)).lexically_normal();
	
	Marco::WriteFile(sourceFilePath, std::format(R"(#include "{}"
)", headerFilePath.string()));
	
	return CommandError{true, "No errors occured"};
}
