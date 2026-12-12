#pragma once

#include <string>


struct CommandError
{
	bool        valid;
	std::string message;

	static const CommandError NoError;
};

inline const CommandError CommandError::NoError{true, "No errors occured"};
