#include "AddOptions/AddOption.h"
#include "AddOptions/AddCodeUnitOption.h"
#include "AddOptions/AddHeaderOption.h"
#include "AddOptions/AddSourceOption.h"
#include "Utils/Macros.h"
#include "Utils/OptionsHelper.h"

CommandError AddOption::AddWithConditions(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
{
	auto headerAndSourceConditions = utils::ConstructHeaderAndSourceConditions(config.addConfig);

	UTILS_EVALUATE_COMMAND_ERROR((utils::ResolveOption<AddHeaderOption, AddSourceOption, AddCodeUnitOption>(headerAndSourceConditions, config, projectRoot, optionPath, optionName)));

	return this->Add(config, projectRoot, optionPath, optionName);
}
