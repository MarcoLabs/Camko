#include "AddOptions/AddCodeUnitOption.h"
#include "AddOptions/AddHeaderOption.h"
#include "AddOptions/AddSourceOption.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <string_view>

CommandError AddCodeUnitOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	AddHeaderOption addHeaderOption{};

	CommandError result = addHeaderOption.Add(config, projectRoot, optionPath, optionName);
	if (! result.valid)
	{
		return result;
	}

	AddSourceOption addSourceOption{};

	result = addSourceOption.Add(config, projectRoot, optionPath, optionName);
	if (! result.valid)
	{
		return result;
	}

	return CommandError{true, "No errors occured"};
}
