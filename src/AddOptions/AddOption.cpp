#include "AddOptions/AddOption.h"
#include "AddOptions/AddCodeUnitOption.h"
#include "AddOptions/AddHeaderOption.h"
#include "AddOptions/AddSourceOption.h"
#include "Utils/Macros.h"
#include "Utils/OptionsHelper.h"
#include <fstream>

CommandError AddOption::AppendHeaderFile(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName, std::string_view content)
{
	std::string headerFilename = std::format("{}.h", optionName);
	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / headerFilename);

	std::ofstream headerFile(headerFilePath, std::ofstream::app);
	UTILS_RETURN_ERROR_IF(! headerFile.is_open(), "Could not open the header file while updating it. Does the file exist?");

	headerFile << std::format(R"(
namespace {}
{{

}}
)", optionName);

	headerFile.close();

	return CommandError::NoError;
}

CommandError AddOption::AddWithConditions(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	auto headerAndSourceConditions = utils::ConstructHeaderAndSourceConditions(config.addConfig);

	UTILS_EVALUATE_COMMAND_ERROR((utils::ResolveOption<AddHeaderOption, AddSourceOption, AddCodeUnitOption>(headerAndSourceConditions, config, projectRoot, optionPath, optionName)));

	return this->Add(config, projectRoot, optionPath, optionName);
}
