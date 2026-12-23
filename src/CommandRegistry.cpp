#include "CommandRegistry.h"
#include "AddCommand.h"
#include "BuildCommand.h"
#include "ExamplesCommand.h"
#include "HelpCommand.h"
#include "InitCommand.h"
#include "RunCommand.h"
#include "TestCommand.h"
#include "UpdateCommand.h"
#include <memory>

CommandRegistry& CommandRegistry::Instance()
{
	static CommandRegistry instance;

	return instance;
}

CommandRegistry::CommandRegistry()
{
	this->m_commands.emplace("init", std::make_unique<InitCommand>());
	this->m_commands.emplace("build", std::make_unique<BuildCommand>());
	this->m_commands.emplace("run", std::make_unique<RunCommand>());
	this->m_commands.emplace("test", std::make_unique<TestCommand>());
	this->m_commands.emplace("examples", std::make_unique<ExamplesCommand>());
	this->m_commands.emplace("add", std::make_unique<AddCommand>());
	this->m_commands.emplace("update", std::make_unique<UpdateCommand>());

	this->m_commands.emplace("help", std::make_unique<HelpCommand>());
	this->m_commands.emplace("--help", std::make_unique<HelpCommand>());
	this->m_commands.emplace("-h", std::make_unique<HelpCommand>());
}

Command* CommandRegistry::Find(const std::string& name) const
{
	auto it = this->m_commands.find(name);

	return it != this->m_commands.end() ? it->second.get() : nullptr;
}