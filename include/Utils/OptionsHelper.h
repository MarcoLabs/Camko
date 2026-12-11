#pragma once

#include "AddOptions/AddOption.h"
#include "CommandError.h"
#include "Config.h"
#include <concepts>
#include <filesystem>
#include <string_view>

namespace utils
{
	template<typename TrueOption, typename FalseOption>
		requires std::derived_from<TrueOption, AddOption> && std::derived_from<FalseOption, AddOption>
	CommandError ResolveOption(bool condition, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
	{
		if (condition)
		{
			TrueOption option{};
			return option.Add(config, projectRoot, optionPath, optionName);
		}

		FalseOption option{};
		return option.Add(config, projectRoot, optionPath, optionName);
	}
}
