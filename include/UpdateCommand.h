#pragma once

#include "Command.h"
#include "CommandError.h"
#include <string>
#include <vector>

class UpdateCommand : public Command
{
public:
	CommandError Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags) override;
	std::string Name() const override;

private:

};
