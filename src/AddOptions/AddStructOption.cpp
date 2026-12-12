#include "AddOptions/AddStructOption.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <string_view>

CommandError AddStructOption::GenerateHeader(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	return AddOption::AppendHeaderFile(config, projectRoot, optionPath, optionName, std::format(R"(
struct {}
{{

}};
)", optionName));
}

CommandError AddStructOption::GenerateSource(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	return CommandError::NoError; // for future updates
}
