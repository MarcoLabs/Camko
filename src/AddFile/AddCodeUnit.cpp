#include "AddFile/AddCodeUnit.h"
#include "AddFile/AddHeader.h"
#include "AddFile/AddSource.h"
#include "CommandError.h"
#include "Config.h"
#include "Utils/Macros.h"
#include <filesystem>
#include <string_view>

CommandError AddCodeUnit::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	AddHeader addHeaderOption{};
	UTILS_EVALUATE_COMMAND_ERROR(addHeaderOption.Add(config, projectRoot, optionPath, optionName));

	AddSource addSourceOption{};
	UTILS_EVALUATE_COMMAND_ERROR(addSourceOption.Add(config, projectRoot, optionPath, optionName));

	return CommandError::NoError;
}
