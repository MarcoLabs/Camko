#include "AddOptions/AddClassOption.h"
#include "CommandError.h"
#include "Config.h"
#include <filesystem>
#include <string_view>

CommandError AddClassOption::Add(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	return AddOption::AppendHeaderFile(config, projectRoot, optionPath, optionName, std::format(R"(
class {}
{{
public:

private:
}};
)", optionName));
}
