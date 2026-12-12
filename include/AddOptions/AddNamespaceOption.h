#pragma once

#include "AddOptions/AddOption.h"

class AddNamespaceOption : public AddOption
{
public:
	CommandError Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName) override;
};
