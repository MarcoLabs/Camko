#include "AddCommand.h"
#include "CommandError.h"
#include "Utils/General.h"
#include "marco/utils/FileUtils.h"
#include <expected>
#include <filesystem>
#include <format>
#include <new>
#include <print>
#include <span>
#include <string_view>
#include <system_error>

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

	auto option = GetOptionType(args[0]);
	if (! option.has_value())
	{
		return option.error();
	}

	std::span<const std::string> paths = std::span<const std::string>(args).subspan(1);
	
	CommandError result = ValidatePaths(paths);
	if (! result.valid)
	{
		return result;
	}
	
	for (const auto& path : paths)
	{
		std::filesystem::path directory = (std::filesystem::path(path) / "..").lexically_normal();
		std::string_view targetOptionName = path;

		if (const auto pos = path.find_last_of('/');
			pos != std::string::npos)
		{
			targetOptionName.remove_prefix(pos + 1);
		}

		CommandError result = AddOptionToProject(*option, config, *projectRoot, directory, targetOptionName);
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

std::expected<AddCommand::AddOption, CommandError> AddCommand::GetOptionType(std::string_view optionString)
{
	if (optionString == "header")
	{
		return AddOption::Header;
	}
	else if (optionString == "source")
	{
		return AddOption::Source;
	}
	else if (optionString == "class")
	{
		return AddOption::Class;
	}
	else
	{
		return std::unexpected(CommandError{false, "Unrecognized add option"});
	}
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

CommandError AddCommand::AddOptionToProject(AddCommand::AddOption addOption, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	try
	{
		std::error_code ec{};
		
		std::filesystem::create_directories(optionPath, ec);
		if (ec)
		{
			return CommandError{false, std::format("Error while creating path to option. Error: {}", ec.message())};
		}

		switch (addOption)
		{
			case AddOption::Header:
				CreateHeaderAt(config, projectRoot, optionPath, optionName);
				break;
			case AddOption::Source:
				CreateSourceAt(config, projectRoot, optionPath, optionName);
				break;
			case AddOption::Class:
				CreateClassAt(config, projectRoot, optionPath, optionName);
				break;
		}
	}
	catch (std::bad_alloc e)
	{
		return CommandError{false, "std::bad_alloc thrown. Not enough memory in system"};
	}

	return CommandError{true, "No errors occured"};
}

CommandError AddCommand::CreateHeaderAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	std::string filename = std::format("{}.h", optionName);

	std::println("projectRoot: {}\nheaderDir: {}\noptionPath: {}\nfilename: {}", projectRoot.string(), config.buildConfig.headerDirectory, optionPath.string(), filename);
	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / filename);
	
	if (std::filesystem::exists(headerFilePath))
	{
		return CommandError{false, std::format("Could not create header file. {} already exists", (optionPath / filename).string())};
	}
	
	Marco::WriteFile(headerFilePath, R"(#pragma once
)");
	std::println("Created file under {}", headerFilePath.string());

	return CommandError{true, "No errors occured"};
}

CommandError AddCommand::CreateSourceAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	CreateHeaderAt(config, projectRoot, optionPath, optionName);
}

CommandError AddCommand::CreateClassAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	
}
