#pragma once

#include "CommandError.h"
#include "Config.h"
#include <filesystem>


namespace utils
{
	CommandError CreateClangdFile(const std::filesystem::path& projectPath, const Config& config);
};
