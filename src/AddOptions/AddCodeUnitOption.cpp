#include "AddOptions/AddCodeUnitOption.h"
#include "AddOptions/AddHeaderOption.h"
#include "AddOptions/AddSourceOption.h"
#include "CommandError.h"
#include "Config.h"
#include "Utils/Macros.h"
#include <filesystem>
#include <string_view>

CommandError AddCodeUnitOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	AddHeaderOption addHeaderOption{};
	UTILS_EVALUATE_COMMAND_ERROR(addHeaderOption.Add(config, projectRoot, optionPath, optionName));

	AddSourceOption addSourceOption{};
	UTILS_EVALUATE_COMMAND_ERROR(addSourceOption.Add(config, projectRoot, optionPath, optionName));

	return CommandError{true, "No errors occured"};
}
