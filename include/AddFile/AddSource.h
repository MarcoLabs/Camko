#pragma once

#include "AddFile/AddFile.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <string_view>

class AddSource : public AddFile
{
public:
	CommandError Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) override;
};
