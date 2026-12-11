#pragma once

#include "AddOptions/AddOption.h"
#include "Command.h"
#include "CommandError.h"
#include <expected>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

class AddCommand : public Command
{
public:
	AddCommand();
	
	CommandError Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags) override;
	std::string Name() const override;

private:
	static CommandError ValidatePaths(const std::span<const std::string>& args);
	
	CommandError AddOptionToProject(std::string_view addOption, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);


	std::unordered_map<std::string, std::shared_ptr<AddOption>>  m_addOptions;
};
