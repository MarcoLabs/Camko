#include "Artifacts.h"
#include "CommandError.h"
#include "Config.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include "marco/toml/Toml.h"
#include "marco/toml/TomlReader.h"
#include <expected>
#include <filesystem>
#include <fstream>


std::expected<Artifacts, CommandError> GetArtifactsByBuildType(BuildType type)
{
	UTILS_RETURN_UNEXPECTED_ERROR_IF(type == BuildType::Invalid, "Unknown build type in the config file");

	auto projectRoot = utils::GetCamkoProjectRootDirectory();
	UTILS_EVALUATE_STD_UNEXPECTED(projectRoot);
	
	std::filesystem::path artifactsDirectory = *projectRoot / ".camko" / "artifacts";

	std::ifstream artifactsTomlFile(artifactsDirectory / std::format("{}.toml", Config::BuildTypeToString(type)));
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! artifactsTomlFile.is_open(), "Could not find the executables. Did you run `camko build` before running?");

	Marco::TomlReader reader{};
	Marco::Toml toml = reader.Parse(artifactsTomlFile);
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! toml["targets"].IsObject(), "Unexpected error in the artifacts. You shouldn't be seeing this.");

	Artifacts artifacts{};
	
	auto& targets = toml["targets"];

	for (auto& [_, target] : targets.AsObject()->get())
	{
		auto type = target["type"];
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! type || ! type->get().IsString(), "Unexpected error in the artifacts. You shouldn't be seeing this. Error: with type not existing or not being a string");

		auto path = target["path"];
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! path || ! path->get().IsString(), "Unexpected error in the artifacts. You shouldn't be seeing this. Error: with path not existing or not being a string");

		if (type->get().AsString()->get() == "executable")
		{
			UTILS_RETURN_UNEXPECTED_ERROR_IF(! artifacts.mainExecutable.empty(), "Unexpected error in the artifacts. You shouldn't be seeing this. Error: more than one main executable file is not allowed");

			artifacts.mainExecutable = std::filesystem::path(path->get().AsString()->get());
		}
		else if (type->get().AsString()->get() == "test")
		{
			UTILS_RETURN_UNEXPECTED_ERROR_IF(! artifacts.testsExecutable.empty(), "Unexpected error in the artifacts. You shouldn't be seeing this. Error: more than one tests executable file is not allowed");

			artifacts.testsExecutable = std::filesystem::path(path->get().AsString()->get());
		}
		else if (type->get().AsString()->get() == "example")
		{
			artifacts.examplesExecutables.push_back(std::filesystem::path(path->get().AsString()->get()));
		}
		else
		{
			return std::unexpected(CommandError{false, "Unexpected error in the artifacts. You shouldn't be seeing this. Error: type is malformed"});
		}
	}

	return artifacts;
}
