#include "Config.h"
#include "CommandError.h"
#include "ConfigFlags.h"
#include "Utils/Macros.h"
#include "marco/toml/TomlReader.h"
#include <expected>
#include <format>
#include <fstream>

Config& Config::Instance()
{
	static Config config{};

	return config;
}

CommandError Config::Parse(const std::filesystem::path& configFilepath)
{
	std::ifstream tomlFile(configFilepath);
	UTILS_RETURN_ERROR_IF(! tomlFile.is_open(), "Could not find the camko config file");

	Marco::TomlReader reader{};
	Marco::Toml toml = reader.Parse(tomlFile);

	tomlFile.close();

	return Parse(toml);
}

CommandError Config::Parse(std::string_view tomlString)
{
	Marco::TomlReader reader{};
	Marco::Toml toml = reader.Parse(tomlString.data());

	return Parse(toml);
}

CommandError Config::Parse(const Marco::Toml& toml)
{
	auto projectConfig = ParseProjectConfig(toml);
	UTILS_EVALUATE_STD_EXPECTED(projectConfig);

	this->projectConfig = *projectConfig;

	auto buildConfig = ParseBuildConfig(toml);
	UTILS_EVALUATE_STD_EXPECTED(buildConfig);

	this->buildConfig = *buildConfig;

	auto testsConfig = ParseTestsConfig(toml);
	UTILS_EVALUATE_STD_EXPECTED(testsConfig);

	this->testsConfig = *testsConfig;

	auto dependenciesConfig = ParseDependenciesConfig(toml);
	UTILS_EVALUATE_STD_EXPECTED(dependenciesConfig);

	this->dependenciesConfig = *dependenciesConfig;
	
	auto examplesConfig = ParseExamplesConfig(toml);
	UTILS_EVALUATE_STD_EXPECTED(examplesConfig);

	this->examplesConfig = *examplesConfig;

	auto extrasConfig = ParseExtrasConfig(toml);
	UTILS_EVALUATE_STD_EXPECTED(extrasConfig);

	this->extrasConfig = *extrasConfig;

	auto mocConfig = ParseMocConfig(toml);
	UTILS_EVALUATE_STD_EXPECTED(mocConfig);

	this->mocConfig = *mocConfig;

	return CommandError::NoError;
}

CommandError Config::FillWithFlags(const std::vector<std::string> commandFlags)
{
	return ConfigFlags::Apply(&Config::Instance(), commandFlags);
}

std::string Config::BuildTypeToString(BuildType type)
{
	switch (type)
	{
		case BuildType::Debug:
			return "Debug";
		case BuildType::Release:
			return "Release";
		case BuildType::MinSizeRel:
			return "MinSizeRel";
		case BuildType::RelWithDebInfo:
			return "RelWithDebInfo";
		case BuildType::Invalid:
			return "Invalid";
	}
}

BuildType Config::StringToBuildType(const std::string& buildTypeString)
{
	if (buildTypeString == "Debug")
	{
		return BuildType::Debug;
	}
	else if (buildTypeString == "Release")
	{
		return BuildType::Release;
	}
	else if (buildTypeString == "MinSizeRel")
	{
		return BuildType::MinSizeRel;
	}
	else if (buildTypeString == "RelWithDebInfo")
	{
		return BuildType::RelWithDebInfo;
	}
	else
	{
		return BuildType::Invalid;
	}
}

std::expected<ProjectConfig, CommandError> Config::ParseProjectConfig(const Marco::Toml& toml)
{
	ProjectConfig config{};

	auto projectSettings = toml["project"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! projectSettings || ! (*projectSettings).get().IsObject(), "Could not find the project table in camko config");

	auto name = (*projectSettings).get()["name"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! name || ! name->get().IsString(), "The name variable in camko config was not set or is not a string");

	config.name = name->get().AsString()->get();

	auto version = (*projectSettings).get()["version"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! version || ! version.value().get().IsString(), "The version variable in camko config was not set or is not a string");

	config.version = version->get().AsString()->get();

	auto description = (*projectSettings).get()["description"];
	if (description)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! description->get().IsString(), "The description variable in camko config must be a string");

		config.description = description->get().AsString()->get();
	}

	return config;
}

std::expected<BuildConfig, CommandError> Config::ParseBuildConfig(const Marco::Toml& toml)
{
	BuildConfig config{};

	auto buildSettings = toml["build"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! buildSettings || ! buildSettings->get().IsObject(), "Could not find the build table in camko config");

	auto type = buildSettings->get()["type"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! type || ! type->get().IsString(), "The build type in the build table is required and must be a string");

	config.type = Config::StringToBuildType(type->get().AsString()->get());

	auto cppVersion = buildSettings->get()["cpp-version"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! cppVersion || ! cppVersion->get().IsNumber(), "The cpp-version in the build table is required and must be a nubmer");

	config.cppVersion = cppVersion->get().AsNumber().value();

	auto sourceDirectory = buildSettings->get()["source-directory"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! sourceDirectory || ! sourceDirectory->get().IsString(), "The source-directory in the build table is required and must be a string");

	config.sourceDirectory = sourceDirectory->get().AsString()->get();

	auto headerDirectory = buildSettings->get()["header-directory"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! headerDirectory || ! headerDirectory->get().IsString(), "The header-directory in the build table is required and must be a string");

	config.headerDirectory = headerDirectory->get().AsString()->get();

	auto buildSystem = buildSettings->get()["build-system"];
	if (buildSystem)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! buildSystem->get().IsString(), "The build-system option in the build table must be a string. Make sure it correctly corresponds to an available build system on your system");

		config.buildSystem = buildSystem->get().AsString()->get();
	}
	
	auto buildSharedLibs = buildSettings->get()["build-shared-libs"];
	if (buildSharedLibs)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! buildSharedLibs->get().IsBool(), "The build-shared-libs option in the build table must be a boolean");

		config.buildSharedLibs = buildSharedLibs->get().AsBool().value();
	}

	auto enableWarnings = buildSettings->get()["enable-warnings"];
	if (enableWarnings)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! enableWarnings->get().IsBool(), "The enable-warnings option in the build table must be a boolean");

		config.enableWarnings = enableWarnings->get().AsBool().value();
	}

	auto warningsAsErrors = buildSettings->get()["warnings-as-errors"];
	if (warningsAsErrors)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! warningsAsErrors->get().IsBool(), "The warnings-as-errors option in the build table must be a boolean");

		config.warningsAsErrors = warningsAsErrors->get().AsBool().value();
	}

	auto enableSanitizers = buildSettings->get()["enable-sanitizers"];
	if (enableSanitizers)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! enableSanitizers->get().IsBool(), "The enable-sanitizers option in the build table must be a boolean");

		config.enableSanitizers = enableSanitizers->get().AsBool().value();
	}

	auto enableLto = buildSettings->get()["enable-lto"];
	if (enableLto)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! enableLto->get().IsBool(), "The enable-lto option in the build table must be a boolean");

		config.enableLto = enableLto->get().AsBool().value();
	}

	auto enableCCache = buildSettings->get()["enable-ccache"];
	if (enableCCache)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! enableCCache->get().IsBool(), "The enable-ccache option in the build table must be a boolean");

		config.enableCcache = enableCCache->get().AsBool().value();
	}

	return config;
}

std::expected<TestsConfig, CommandError> Config::ParseTestsConfig(const Marco::Toml& toml)
{
	auto testsSettings = toml["tests"];
	if (! testsSettings)
	{
		return TestsConfig{};
	}

	UTILS_RETURN_UNEXPECTED_ERROR_IF(! testsSettings->get().IsObject(), "Could not find the tests table in camko config. Is it a table");

	TestsConfig config{};

	auto enableTests = testsSettings->get()["enable-tests"];
	if (! enableTests)
	{
		config.enableTests = false;
	}
	else
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! enableTests->get().IsBool(), "The enable-tests option in the tests table must be a boolean");

		config.enableTests = enableTests->get().AsBool().value();
	}

	if (! config.enableTests)
	{
		return config;
	}

	auto testsDirectory = testsSettings->get()["tests-directory"];
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! testsDirectory || ! testsDirectory->get().IsString(), "Could not find the tests-directory field in the tests table in camko config");

	config.testsDirectory = testsDirectory->get().AsString()->get();

	return config;
}

std::expected<std::vector<DependencyConfig>, CommandError> Config::ParseDependenciesConfig(const Marco::Toml& toml)
{
	auto dependenciesSettings = toml["dependencies"];
	if (! dependenciesSettings || ! dependenciesSettings->get().IsArray())
	{
		return {};
	}

	std::vector<DependencyConfig> dependencies{};

	const Marco::TomlArray dependenciesArr = dependenciesSettings->get().AsArray().value().get();

	for (const auto& dependency : dependenciesArr)
	{
		auto libPackageName = dependency["find-package-name"];
		if (libPackageName && libPackageName->get().IsString())
		{
			dependencies.push_back(SmallDependencyConfig{libPackageName->get().AsString()->get()});

			continue;
		}

		RegularDependencyConfig config{};

		auto name = dependency["name"];
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! name || ! name->get().IsString(), "The name in the dependencies array does not exist or isnt a string");

		config.name = name->get().AsString()->get();

		auto repo = dependency["repo"];
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! repo || ! repo->get().IsString(), "The repo in the dependencies array does not exist or isnt a string");

		config.repo = repo->get().AsString()->get();

		auto version = dependency["version"];
		if (version)
		{
			UTILS_RETURN_UNEXPECTED_ERROR_IF(! version->get().IsString(), "The version in the dependencies array does not exist or isnt a string");

			config.version = version->get().AsString()->get();
		}


		auto linkTarget = dependency["link-target"];
		if (linkTarget)
		{
			UTILS_RETURN_UNEXPECTED_ERROR_IF(! linkTarget->get().IsString(), "The link-target in the dependencies array isnt a string");

			config.linkTarget = linkTarget->get().AsString()->get();
		}
		else
		{
			config.linkTarget = std::format("{0}::{0}", config.name);
		}

		dependencies.push_back(config);
	}

	return dependencies;
}

std::expected<ExamplesConfig,CommandError> Config::ParseExamplesConfig(const Marco::Toml& toml)
{
	auto examplesSettings = toml["examples"];
	if (! examplesSettings || ! examplesSettings->get().IsObject())
	{
		return ExamplesConfig{};
	}

	auto enableExamples = examplesSettings->get()["enable-examples"];
	if (! enableExamples)
	{
		return ExamplesConfig{};
	}
	
	UTILS_RETURN_UNEXPECTED_ERROR_IF(! enableExamples->get().IsBool(), "The enable-examples in the examples table isnt a bool");

	ExamplesConfig config{};

	config.enableExamples = enableExamples->get().AsBool().value();

	if (config.enableExamples)
	{
		auto examplesDirectory = examplesSettings->get()["examples-directory"];
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! examplesDirectory || ! examplesDirectory->get().IsString(), "Could not find the examples-directory field in the tests table in camko config");

		config.examplesDirectory = examplesDirectory->get().AsString()->get();
	}

	return config;
}

std::expected<ExtrasConfig, CommandError> Config::ParseExtrasConfig(const Marco::Toml& toml)
{
	auto extrasSettings = toml["extras"];
	if (! extrasSettings || ! extrasSettings->get().IsObject())
	{
		return ExtrasConfig{};
	}

	ExtrasConfig config{};
	
	auto preserveCache = extrasSettings->get()["preserve-cache"];
	if (preserveCache)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! preserveCache->get().IsBool(), "The preserve-cache in the extras table must be a bool");

		config.preserveCache = preserveCache->get().AsBool().value();
	}

	return config;
}

std::expected<MocConfig, CommandError> Config::ParseMocConfig(const Marco::Toml& toml)
{
	auto mocSettings = toml["moc"];
	if (! mocSettings || ! mocSettings->get().IsObject())
	{
		return MocConfig{};
	}

	MocConfig config{};

	auto enableMoc = mocSettings->get()["enable-moc"];
	if (enableMoc)
	{
		UTILS_RETURN_UNEXPECTED_ERROR_IF(! enableMoc->get().IsBool(), "The enable-moc in the moc table must be a bool");

		config.enableMoc = enableMoc->get().AsBool().value();
	}

	return config;
}
