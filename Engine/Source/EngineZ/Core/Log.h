#pragma once

#include <source_location>
#include <string_view>

namespace EngineZ
{
	enum class ELogState
	{
		Info,
		Warning,
		Error,
		Fatal

	};

	/// Writes one line to the console: who wrote it, the state, the file, the line and the message.
	/// @note Never pass Location. The compiler fills it in with the place that called Log.
	void Log(const ELogState LogState, const std::string_view Message,
		const std::source_location& Location = std::source_location::current());
}
