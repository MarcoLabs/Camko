#include "AddOptions/AddStructOption.h"
#include "AddOptions/AddCodeUnitOption.h"
#include "AddOptions/AddHeaderOption.h"
#include "AddOptions/AddSourceOption.h"
#include "CommandError.h"
#include "Config.h"
#include "Utils/Macros.h"
#include "Utils/OptionsHelper.h"
#include <filesystem>
#include <fstream>
#include <string_view>

CommandError AddStructOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	auto conditions = utils::ConstructHeaderAndSourceConditions(config.addConfig);
	
	CommandError result = utils::ResolveOption<AddHeaderOption, AddSourceOption, AddCodeUnitOption>(conditions, config, projectRoot, optionPath, optionName);
	UTILS_EVALUATE_COMMAND_ERROR(result);

	std::string headerFilename = std::format("{}.h", optionName);
	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / headerFilename);

	std::ofstream headerFile(headerFilePath, std::ofstream::app);
	if (! headerFile.is_open())
	{
		return CommandError{false, "Could not open the header file while updating it. Does the file exist?"};
	}

	headerFile << std::format(R"(
struct {}
{{

}};
)", optionName);

	headerFile.close();

	return CommandError{true, "No errours occured"};
}
