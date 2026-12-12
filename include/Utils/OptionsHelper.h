#pragma once

#include "AddFile/AddFile.h"
#include "CommandError.h"
#include "Config.h"
#include <array>
#include <cassert>
#include <concepts>
#include <filesystem>
#include <string_view>

namespace utils
{
	std::array<bool, 2> ConstructHeaderAndSourceConditions(const AddConfig& addConfig);
	bool HeaderFileExists(const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName);
	
	template<typename FirstOption, typename ...Rest>
		requires std::derived_from<FirstOption, AddFile> && (std::derived_from<Rest, AddFile> && ...)
	CommandError ResolveOption(std::span<const bool> conditions, const Config& config, const std::filesystem::path& projectRoot, const std::filesystem::path& optionPath, std::string_view optionName)
	{
		assert(sizeof...(Rest) == conditions.size());

		if constexpr (sizeof...(Rest) == 0)
		{
			FirstOption option{};
			return option.Add(config, projectRoot, optionPath, optionName);
		}
		else
		{
			if (conditions.front())
			{
				FirstOption option{};
				return option.Add(config, projectRoot, optionPath, optionName);
			}

			return ResolveOption<Rest...>(conditions.subspan(1), config, projectRoot, optionPath, optionName);
		}
	}
}
