#include "Utils/Clangd.h"
#include "Config.h"
#include "Defaults.h"
#include "Utils/General.h"
#include "Utils/Macros.h"
#include <format>
#include <fstream>

CommandError utils::CreateClangdFile(const std::filesystem::path &projectPath, const Config& config)
{
	std::ofstream clangdFile(projectPath / ".clangd");
	UTILS_RETURN_ERROR_IF(! clangdFile.is_open(), "Could not create .clangd file");

	clangdFile << defaults::kClangFile << '/' << config.buildConfig.buildSystem << '\n';

	if (config.mocConfig.enableMoc)
	{
		const auto moccInclude = projectPath / ".camko" / "deps" / "mocc-main" / "moc" / "include";
		const auto headerDir = projectPath / config.buildConfig.headerDirectory;
		const auto genDir = GetBuildFolderPath(projectPath, config.buildConfig.buildSystem) / "gen";

		clangdFile << std::format(
			"  Add:\n"
			"    - -xc++\n"
			"    - \"--include={0}/mocc_stub.h\"\n"
			"    - \"--include={0}/mocc_macros.h\"\n"
			"    - \"-I{1}\"\n"
			"  Remove:\n"
			"    - \"-I{2}*\"\n"
			"\n"
			"Diagnostics:\n"
			"  Suppress: [case_not_in_switch, default_not_in_switch]\n",
			moccInclude.generic_string(),
			headerDir.generic_string(),
			genDir.generic_string()
		);
	}

	clangdFile.close();

	return CommandError::NoError;
}
