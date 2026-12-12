#include "AddOptions/AddNamespaceOption.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <string_view>

CommandError AddNamespaceOption::GenerateHeader(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	return AddOption::AppendHeaderFile(config, projectRoot, optionPath, optionName, std::format(R"(
namespace {}
{{

}}
)", optionName));
}

CommandError AddNamespaceOption::GenerateSource(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	return CommandError::NoError; // for future updates
}
