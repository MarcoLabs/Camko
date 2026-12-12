#include "AddOptions/AddClassOption.h"
#include "Utils/Macros.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <fstream>
#include <string_view>

CommandError AddClassOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	std::string headerFilename = std::format("{}.h", optionName);
	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / headerFilename);

	std::ofstream headerFile(headerFilePath, std::ofstream::app);
	UTILS_RETURN_ERROR_IF(! headerFile.is_open(), "Could not open the header file while updating it. Does the file exist?");

	headerFile << std::format(R"(
class {}
{{
public:

private:
}};
)", optionName);

	headerFile.close();

	return CommandError::NoError;
}
