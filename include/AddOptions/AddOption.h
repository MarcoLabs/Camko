#pragma once

#include "CommandError.h"
#include <Config.h>
#include <filesystem>
#include <string_view>

class AddOption
{
public:
	static CommandError AppendHeaderFile(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName, std::string_view content);

	virtual CommandError Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) = 0;

	CommandError AddWithConditions(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);

	virtual ~AddOption() = default;
};
