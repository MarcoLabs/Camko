#include "AddCommand.h"
#include "CommandError.h"
#include "Utils/General.h"
#include "marco/utils/FileUtils.h"
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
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
		std::filesystem::path directory = std::filesystem::path(path).parent_path();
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
	CommandError result{};
	
	switch (addOption)
	{
		case AddOption::Header:
			result = CreateHeaderAt(config, projectRoot, optionPath, optionName);
			break;
		case AddOption::Source:
			result = CreateSourceAt(config, projectRoot, optionPath, optionName);
			break;
		case AddOption::Class:
			result = CreateClassAt(config, projectRoot, optionPath, optionName);
			break;
	}

	if (! result.valid)
	{
		return result;
	}

	return CommandError{true, "No errors occured"};
}

CommandError AddCommand::CreateHeaderAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	std::string filename = std::format("{}.h", optionName);

	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / filename);
	
	if (! std::filesystem::exists(headerFilePath))
	{
		CommandError result = CreateDirectories(headerFilePath.parent_path());
		if (! result.valid)
		{
			return result;
		}
	}
	else
	{
		return CommandError{false, std::format("Could not create header file. {} already exists", headerFilePath.string())};
	}
	
	Marco::WriteFile(headerFilePath, R"(#pragma once
)");
	std::println("headerFilePath: {}", headerFilePath.string());

	return CommandError{true, "No errors occured"};
}

CommandError AddCommand::CreateSourceAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	CommandError result = CreateHeaderAt(config, projectRoot, optionPath, optionName);
	if (! result.valid)
	{
		return result;
	}

	std::string sourceFilename = std::format("{}.cpp", optionName);
	std::filesystem::path sourceFilePath(projectRoot / config.buildConfig.sourceDirectory / optionPath / sourceFilename);

	if (! std::filesystem::exists(sourceFilePath))
	{
		CommandError result = CreateDirectories(sourceFilePath.parent_path());
		if (! result.valid)
		{
			return result;
		}
	}
	else
	{
		return CommandError{false, std::format("Could not create source file. {} already exists", sourceFilePath.string())};
	}

	std::filesystem::path headerFilePath = (optionPath / std::format("{}.h", optionName)).lexically_normal();
	
	Marco::WriteFile(sourceFilePath, std::format(R"(#include "{}"
)", headerFilePath.string()));
	
	return CommandError{true, "No errors occured"};
}

CommandError AddCommand::CreateClassAt(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	CommandError result = CreateSourceAt(config, projectRoot, optionPath, optionName);
	if (! result.valid)
	{
		return result;
	}

	std::string headerFilename = std::format("{}.h", optionName);
	std::filesystem::path headerFilePath(projectRoot / config.buildConfig.headerDirectory / optionPath / headerFilename);

	std::string sourceFilename = std::format("{}.cpp", optionName);
	std::filesystem::path sourceFilePath(projectRoot / config.buildConfig.sourceDirectory / optionPath / sourceFilename);

	std::ofstream headerFile(headerFilePath, std::ofstream::app);
	if (! headerFile.is_open())
	{
		return CommandError{false, "Could not open the header file while updating it. Does the file exist?"};
	}
	
	headerFile << std::format(R"(
class {}
{{
public:

private:
}};
)", optionName);

	headerFile.close();

	return CommandError{true, "No errors occured"};
}

CommandError AddCommand::CreateDirectories(const std::filesystem::path& directories)
{
	try
	{
		std::error_code ec{};

		std::filesystem::create_directories(directories, ec);
		if (ec)
		{
			return CommandError{false, std::format("Error while creating path to option. Error: {}", ec.message())};
		}
	}
	catch (const std::bad_alloc& e)
	{
		return CommandError{false, "std::bad_alloc thrown. Not enough memory in system"};
	}

	return CommandError{true, "No errors occured"};
}
