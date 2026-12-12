#pragma once

#define UTILS_EVALUATE_COMMAND_ERROR(result) \
do { \
	if (! result.valid) \
	{ \
		return result; \
	} \
} while (false)

#define UTILS_EVALUATE_STD_UNEXPECTED(expected) \
do { \
	if (! expected.has_value()) \
	{ \
		return expected.error(); \
	} \
} while (false)
