#pragma once

#include "AddOptions/AddOption.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <string_view>

class AddNamespaceOption : public AddOption
{
protected:
	CommandError GenerateHeader(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) override;
	CommandError GenerateSource(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) override;
};
