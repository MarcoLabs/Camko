#pragma once

#include "AddOptions/AddOption.h"
#include "CommandError.h"
#include "Config.h"
#include <array>
#include <concepts>
#include <cstddef>
#include <filesystem>
#include <string_view>

namespace utils
{
	template<typename FirstOption, typename ...Rest, size_t N>
		requires std::derived_from<FirstOption, AddOption> && (std::derived_from<Rest, AddOption> && ...)
	CommandError ResolveOption(std::array<bool, N> conditions, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
	{
		static_assert(N - 1 == conditions.size(), "Number of conditions must be one less than the number of provided AddOptions");

		if (conditions.empty()) // ...Rest is empty
		{
			FirstOption option{};
			return option.Add(config, projectRoot, optionPath, optionName);
		}

		if (conditions.front())
		{
			FirstOption option{};

			CommandError result = option.Add(config, projectRoot, optionPath, optionName);
			if (! result.valid)
			{
				return result;
			}
		}

		return ResolveOption<Rest...>(conditions.subspan(1), config, projectRoot, optionPath, optionName);
	}
}
