#include "Utils/Clangd.h"
#include "Defaults.h"
#include "Utils/Macros.h"
#include <fstream>

CommandError utils::CreateClangdFile(const std::filesystem::path &projectPath, const std::string &buildSystem)
{
	std::ofstream clangdFile(projectPath / ".clangd");
	UTILS_RETURN_ERROR_IF(! clangdFile.is_open(), "Could not create .clangd file");

	clangdFile << defaults::kClangFile << '/' << buildSystem << '\n';
	clangdFile.close();

	return CommandError::NoError;
}
