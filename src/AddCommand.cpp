#include "AddCommand.h"
#include "AddOptions/AddClassOption.h"
#include "AddOptions/AddEnumOption.h"
#include "AddOptions/AddHeaderOption.h"
#include "AddOptions/AddSourceOption.h"
#include "AddOptions/AddStructOption.h"
#include "CommandError.h"
#include "Utils/General.h"
#include <expected>
#include <filesystem>
#include <format>
#include <memory>
#include <span>
#include <string_view>

AddCommand::AddCommand()
{
	this->m_addOptions.emplace("header", std::make_shared<AddHeaderOption>());
	this->m_addOptions.emplace("source", std::make_shared<AddSourceOption>());
	this->m_addOptions.emplace("class",  std::make_shared<AddClassOption>());
	this->m_addOptions.emplace("enum",   std::make_shared<AddEnumOption>());
	this->m_addOptions.emplace("struct", std::make_shared<AddStructOption>());
}

CommandError AddCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	if (args.size() < 2)
	{
		return CommandError{false, "Not enough arguments"};
	}
	
	auto projectRoot = utils::GetCamkoProjectRootDirectory();
	if (! projectRoot.has_value())
	{
		return projectRoot.error();
	}

	std::string_view option = args[0];

	std::span<const std::string> paths = std::span<const std::string>(args).subspan(1);
	
	CommandError result = ValidatePaths(paths);
	if (! result.valid)
	{
		return result;
	}
	
	for (const auto& path : paths)
	{
		std::filesystem::path directory = std::filesystem::path(path).parent_path();
		std::string_view targetOptionName = path;

		if (const auto pos = path.find_last_of('/');
			pos != std::string::npos)
		{
			targetOptionName.remove_prefix(pos + 1);
		}

		CommandError result = AddOptionToProject(option, config, *projectRoot, directory, targetOptionName);
		if (! result.valid)
		{
			return result;
		}
	}
	
	return CommandError{true, "No errors occured"};
}

std::string AddCommand::Name() const
{
	return "add";
}

CommandError AddCommand::ValidatePaths(const std::span<const std::string>& paths)
{
	for (const auto& path : paths)
	{
		if (path.find("..") != std::string::npos || path[0] == '/')
		{
			return CommandError{false, std::format("Path {} must not include any instance of \"..\" nor a / at the beginning", path)};
		}
	}

	return CommandError{true, "No errors occured"};
}

CommandError AddCommand::AddOptionToProject(std::string_view option, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	if (this->m_addOptions.find(std::string(option)) == this->m_addOptions.end())
	{
		return CommandError{false, std::format("Unknown option: {}", option)};
	}

	CommandError result = this->m_addOptions.at(std::string(option))->Add(config, projectRoot, optionPath, optionName);
	if (! result.valid)
	{
		return result;
	}
	
	return CommandError{true, "No errors occured"};
}
