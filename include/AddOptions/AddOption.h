#pragma once

#include "CommandError.h"
#include <Config.h>
#include <filesystem>
#include <string_view>

class AddOption
{
public:
	virtual CommandError Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) = 0;

	virtual ~AddOption() = default;
};
