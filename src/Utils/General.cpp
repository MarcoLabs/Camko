#include "Utils/General.h"
#include "CommandError.h"
#include "Defaults.h"
#include "Utils/Macros.h"
#include "marco/utils/FileUtils.h"
#include <expected>
#include <filesystem>
#include <format>
#include <new>
#include <system_error>

std::expected<std::filesystem::path, CommandError> utils::GetCamkoProjectRootDirectory()
{
	std::filesystem::path currentPath = std::filesystem::current_path();

	std::error_code ec{};

	while (! currentPath.empty())
	{
		std::filesystem::path camkoDirPath = currentPath / ".camko";

		if (std::filesystem::is_directory(camkoDirPath, ec))
		{
			return currentPath;
		}

		UTILS_RETURN_UNEXPECTED_ERROR_IF(ec && ec != std::errc::no_such_file_or_directory, std::format("OS error accessing path '{}': {}", currentPath.string(), ec.message()));

		std::filesystem::path parent = currentPath.parent_path();
		if (parent == currentPath)
		{
			break;
		}

		currentPath = std::move(parent);
	}

	return std::unexpected(CommandError{false, "Error: Could not find an active camko project"});
}

CommandError utils::FillConfigFile(const std::string_view& content)
{
	auto projectRoot = GetCamkoProjectRootDirectory();
	UTILS_EVALUATE_STD_EXPECTED(projectRoot);

	Marco::WriteFile(*projectRoot / defaults::kConfigFileName, content.data());

	return CommandError::NoError;
}

std::filesystem::path utils::GetBuildFolderPath(const std::filesystem::path& projectRoot, const std::string& buildSystem)
{
	return projectRoot / ".camko" / "build" / buildSystem;
}

std::error_code utils::RemoveAllFoldersFrom(const std::filesystem::path& path, const std::string& except)
{
	std::error_code ec{};

	for (const auto& file : std::filesystem::directory_iterator(path, ec))
	{
		
		if (std::filesystem::is_directory(file) && file.path().filename().string() != except)
		{
			std::filesystem::remove_all(file);
		}
	}

	return ec;
}

std::filesystem::path utils::GetDependenciesFolderPath(const std::filesystem::path& projectRoot)
{
	return projectRoot / ".camko" / "dep";
}

CommandError utils::CreateDirectories(const std::filesystem::path& path)
{
	try
	{
		std::error_code ec{};

		std::filesystem::create_directories(path, ec);
		if (ec)
		{
			return CommandError{false, std::format("Error while creating path to option. Error: {}", ec.message())};
		}
	}
	catch (const std::bad_alloc& e)
	{
		return CommandError{false, "std::bad_alloc thrown. Not enough memory in system"};
	}

	return CommandError::NoError;
}

CommandError utils::RemoveDirectories(const std::filesystem::path& path)
{
	try
	{
		std::error_code ec{};

		std::filesystem::remove_all(path, ec);
		if (ec)
		{
			return CommandError{false, std::format("Error while creating path to option. Error: {}", ec.message())};
		}
	}
	catch (const std::bad_alloc& e)
	{
		return CommandError{false, "std::bad_alloc thrown. Memory allocation failed"};
	}

	return CommandError::NoError;
}
