#include <EngineZ/Core/Log.h>

#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>

namespace EngineZ
{
	namespace
	{
		const std::string& GAME_FOLDER_NAME = "Games";
		const std::string& ENGINE_FOLDER_NAME = "EngineZ";
		constexpr std::string_view GAME_LABEL = "Game";
		constexpr std::string_view ENGINE_LABEL = "EngineZ";

		// The last matching folder wins, so a repo cloned into a folder called Games still labels engine files right
		std::string_view GetOriginName(const std::string_view FilePath)
		{
			namespace Fs = std::filesystem;
			std::string_view Origin = "Unknown";

			for (const Fs::path& Folder : Fs::path(FilePath).parent_path())
			{
				if (Folder == GAME_FOLDER_NAME)
				{
					Origin = GAME_LABEL;
				}
				else if (Folder == ENGINE_FOLDER_NAME)
				{
					Origin = ENGINE_LABEL;
				}
			}

			return Origin;
		}

		std::string GetFileName(std::string_view FilePath)
		{
			namespace Fs = std::filesystem;
			return Fs::path(FilePath).filename().string();
		}

		std::string_view GetStateName(const ELogState LogState)
		{
			switch (LogState)
			{
			case ELogState::Info:
				return "Info";
			case ELogState::Warning:
				return "Warning";
			case ELogState::Error:
				return "Error";
			case ELogState::Fatal:
				return "Fatal";
			}

			assert(false && "GetStateName was given an unknown ELogState");
			return "Unknown";
		}

	}

	void Log(const ELogState LogState, const std::string_view Message, const std::source_location& Location)
	{
		const std::string FileName = GetFileName(Location.file_name());
		const std::string_view OriginFolder = GetOriginName(Location.file_name());

		std::string_view State = GetStateName(LogState);

		std::cout << "[" << OriginFolder << " - " <<
			State << " - " <<
			FileName << " - " <<
			Location.line() << "] " <<
			Message << std::endl;
	}

}
