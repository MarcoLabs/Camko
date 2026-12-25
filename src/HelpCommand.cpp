#include "HelpCommand.h"
#include "CommandError.h"
#include "Defaults.h"
#include "Utils/Macros.h"
#include <iostream>
#include <string>
#include <vector>

const std::unordered_map<std::string, std::string_view> HelpCommand::helpMessages = {
	{"init",
R"(
Scaffold a new camko project

USAGE:
camko init [DIRECTORY]

ARGS:
<DIRECTORY>    Where to create the project [default: .]

OPTIONS:
-h, --help    Print help information

This creates the standard project layout: src/, include/, a starter
camko config, .gitignore and a starter main.cpp.
)"},
	{"build",
R"(
Generate the CMake project and compile it

USAGE:
camko build

OPTIONS:
-h, --help    Print help information

Regenerates .camko/CMakeLists.txt from camko config and invokes CMake to
compile the project. No flags are currently supported — build behavior
is controlled entirely through camko config.
)"},
	{"run",
R"(
Build the project, then run the resulting executable

USAGE:
camko run [ARGS]...

ARGS:
<ARGS>...    Arguments forwarded to the program's main(argc, argv)

OPTIONS:
-h, --help    Print help information

Builds the project first (equivalent to `camko build`), then runs the
resulting executable. Whether anything needs recompiling is left up to
CMake's own incremental build logic.
)"},
	{"test",
R"(
Build the project, then run the test suite

USAGE:
camko test

OPTIONS:
-h, --help    Print help information

Builds the project and then runs the test suite via CTest. Only files
ending in _test.cpp inside the configured tests directory are picked up,
and only Google Test is supported.

Note: this always attempts to build and run tests, regardless of the
[tests].enable-tests setting in camko config. If tests-directory is
missing, empty, or has no matching files, expect CMake/CTest to fail
or report no tests found rather than being skipped cleanly.
)"},
	{"examples",
R"(
Build the project, then run every discovered example

USAGE:
camko examples

OPTIONS:
-h, --help    Print help information

Builds the project, then runs every example under examples/. An example
is any subfolder containing its own main.cpp — folders without one are
skipped. Subfolders are searched recursively, so nested examples (e.g.
examples/networking/tcp/main.cpp) are discovered too.

Before each example runs, camko prints its name so output from
different examples doesn't blur together. Examples run one at a time,
in sequence.
)"},
	{"help",
R"(
Print this message or the help of the given subcommand

USAGE:
camko help [COMMAND]

ARGS:
<COMMAND>    The subcommand to show help for
)"},
	{"add",
R"(
Usage: camko add <option> <path>...

Creates new header files, source files or classes in the current camko project.

Options:
	header	Create <header-directory>/<path>.h
	source	Create the header, plus <source-directory>/<path>.cpp
	class	Create the header and source, with an empty class named after the file

Arguments:
	path	Path of the new file, relative to the header or source directory, without
		an extension. The last part is the file name and any missing directories
		are created. Multiple paths can be given.

Notes:
	- Must be run from inside a camko project.
	- Paths must be relative: they may not start with '/' or contain '..'.
	- Existing files are never overwritten; the command fails instead.
	- Paths are processed in order and the command stops at the first error.

Examples:
	camko add header utils
	camko add source networking/client
	camko add class shapes/Circle shapes/Square
)"},
	{"update",
R"(
Reinstall the project's dependencies and the moc

USAGE:
camko update

OPTIONS:
-h, --help    Print help information

Reinstalls every dependency listed under [[dependencies]] in camko config.
If enable-moc is set to true in the [moc] table, the moc is reinstalled
as well.

Google Test is not reinstalled, since camko always downloads the same
version of it.

Note: must be run from inside a camko project.
)"}
};

CommandError HelpCommand::Execute(const Config& config, const std::vector<std::string>& args, bool ranWithCustomFlags)
{
	UTILS_RETURN_ERROR_IF(args.size() > 1, "Too many arguments");

	if (args.empty())
	{
		std::cout << defaults::kDefaultHelpMessage << std::endl;

		return CommandError::NoError;
	}

	std::string command = args[0];
	UTILS_RETURN_ERROR_IF(helpMessages.find(command) == helpMessages.end(), "Unknown argument. Try camko help [COMMAND] for more information");

	std::cout << helpMessages.at(command) << std::endl;

	return CommandError::NoError;
}

std::string HelpCommand::Name() const
{
	return "help";
}
