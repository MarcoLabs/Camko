#include "Utils/OptionsHelper.h"
#include "Config.h"
#include <array>

std::array<bool, 2> utils::ConstructHeaderAndSourceConditions(const AddConfig& addConfig)
{
	return std::array{addConfig.headerOnly, addConfig.source};
}
