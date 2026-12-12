#pragma once

#include "CommandError.h"
#include <Config.h>
#include <filesystem>
#include <string_view>

class AddOption
{
public:
	static CommandError AppendHeaderFile(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName, std::string_view content);

	CommandError Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);

	CommandError AddWithConditions(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);

	virtual ~AddOption() = default;

protected:
	virtual CommandError GenerateHeader(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) = 0;
	virtual CommandError GenerateSource(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) = 0;
};
