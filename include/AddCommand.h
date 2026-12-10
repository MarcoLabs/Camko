#pragma once

#include "Command.h"
#include "CommandError.h"
#include <expected>
#include <string>
#include <vector>

class AddCommand : public Command
{
public:
	CommandError Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags) override;
	std::string Name() const override;

private:
	enum class AddOption
	{
		Header,
		Source,
		Class
	};
	
	static std::expected<AddOption, CommandError> GetOptionType(std::string_view optionString);
	
	static CommandError ValidatePaths(const std::span<const std::string>& args);
	static CommandError AddOptionToProject(AddCommand::AddOption addOption, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);

	static CommandError CreateHeaderAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);
	static CommandError CreateSourceAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);
	static CommandError CreateClassAt (const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);

	static CommandError CreateDirectories(const std::filesystem::path& directories);
};
