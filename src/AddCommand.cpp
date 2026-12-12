#include "AddCommand.h"
#include "AddOptions/AddClassOption.h"
#include "AddOptions/AddEnumOption.h"
#include "AddOptions/AddNamespaceOption.h"
#include "AddOptions/AddStructOption.h"
#include "CommandError.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include <expected>
#include <filesystem>
#include <format>
#include <memory>
#include <span>
#include <string_view>

AddCommand::AddCommand()
{
	this->m_addOptions.emplace("class",     std::make_shared<AddClassOption>());
	this->m_addOptions.emplace("enum",      std::make_shared<AddEnumOption>());
	this->m_addOptions.emplace("struct",    std::make_shared<AddStructOption>());
	this->m_addOptions.emplace("namespace", std::make_shared<AddNamespaceOption>());
}

CommandError AddCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	UTILS_RETURN_ERROR_IF(args.size() < 2, "Not enough arguments");
	
	auto projectRoot = utils::GetCamkoProjectRootDirectory();
	UTILS_EVALUATE_STD_UNEXPECTED(projectRoot);

	std::string_view option = args[0];

	std::span<const std::string> paths = std::span<const std::string>(args).subspan(1);
	
	UTILS_EVALUATE_COMMAND_ERROR(ValidatePaths(paths));
	
	for (const auto& path : paths)
	{
		std::filesystem::path directory = std::filesystem::path(path).parent_path();
		std::string_view targetOptionName = path;

		if (const auto pos = path.find_last_of('/');
			pos != std::string::npos)
		{
			targetOptionName.remove_prefix(pos + 1);
		}

		UTILS_EVALUATE_COMMAND_ERROR(AddOptionToProject(option, config, *projectRoot, directory, targetOptionName));
	}
	
	return CommandError::NoError;
}

std::string AddCommand::Name() const
{
	return "add";
}

CommandError AddCommand::ValidatePaths(const std::span<const std::string>& paths)
{
	for (const auto& path : paths)
	{
		UTILS_RETURN_ERROR_IF(path.find("..") != std::string::npos || path[0] == '/', std::format("Path {} must not include any instance of \"..\" nor a / at the beginning", path));
	}

	return CommandError::NoError;
}

CommandError AddCommand::AddOptionToProject(std::string_view option, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	UTILS_RETURN_ERROR_IF(this->m_addOptions.find(std::string(option)) == this->m_addOptions.end(), std::format("Unknown option: {}", option));

	UTILS_EVALUATE_COMMAND_ERROR(this->m_addOptions.at(std::string(option))->AddWithConditions(config, projectRoot, optionPath, optionName));
	
	return CommandError::NoError;
}
