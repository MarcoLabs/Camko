#include "AddOptions/AddSourceOption.h"
#include "CommandError.h"
#include "Config.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include "marco/utils/FileUtils.h"
#include <filesystem>
#include <string_view>

CommandError AddSourceOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	std::string sourceFilename = std::format("{}.cpp", optionName);
	std::filesystem::path sourceFilePath(projectRoot / config.buildConfig.sourceDirectory / optionPath / sourceFilename);

	UTILS_RETURN_ERROR_IF(std::filesystem::exists(sourceFilePath), std::format("Could not create source file. {} already exists", sourceFilePath.string()));
	
	UTILS_EVALUATE_COMMAND_ERROR(utils::CreateDirectories(sourceFilePath.parent_path()));

	std::filesystem::path headerFilePath = (optionPath / std::format("{}.h", optionName)).lexically_normal();
	
	Marco::WriteFile(sourceFilePath, std::format(R"(#include "{}"
)", headerFilePath.string()));
	
	return CommandError{true, "No errors occured"};
}
