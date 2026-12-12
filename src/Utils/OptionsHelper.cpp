#include "Utils/OptionsHelper.h"
#include "Config.h"
#include <array>
#include <filesystem>

std::array<bool, 2> utils::ConstructHeaderAndSourceConditions(const AddConfig& addConfig)
{
	return std::array{addConfig.headerOnly, addConfig.source};
}

bool utils::HeaderFileExists(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	std::string headerFilename = std::format("{}.h", optionName);
	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / headerFilename);

	return std::filesystem::exists(headerFilePath);
}
