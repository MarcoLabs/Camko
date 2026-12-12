#include "AddOptions/AddEnumOption.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <string_view>

CommandError AddEnumOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	return AddOption::AppendHeaderFile(config, projectRoot, optionPath, optionName, std::format(R"(
enum class {}
{{

}};
)", optionName));
}
