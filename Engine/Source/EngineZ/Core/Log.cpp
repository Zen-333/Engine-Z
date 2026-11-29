#include <EngineZ/Core/Log.h>

#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>

#ifdef _WIN32
	#ifndef NOMINMAX
		#define NOMINMAX
	#endif
	#ifndef WIN32_LEAN_AND_MEAN
		#define WIN32_LEAN_AND_MEAN
	#endif
	#include <windows.h>
#endif

namespace EngineZ
{
	namespace
	{
		constexpr std::string_view GAME_FOLDER_NAME = "Games";
		constexpr std::string_view ENGINE_FOLDER_NAME = "EngineZ";
		constexpr std::string_view GAME_LABEL = "Game";
		constexpr std::string_view ENGINE_LABEL = "EngineZ";

		struct SavedColors
		{
			bool IsSaved = false;
			unsigned short Attributes = 0;
		};

		// The last matching folder wins, so a repo cloned into a folder called Games still labels engine files right
		[[nodiscard]] std::string_view GetOriginName(const std::string_view FilePath)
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

		[[nodiscard]] std::string GetFileName(std::string_view FilePath)
		{
			namespace Fs = std::filesystem;
			return Fs::path(FilePath).filename().string();
		}

		[[nodiscard]] std::string_view GetStateName(const ELogState LogState)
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

#ifdef _WIN32
		[[nodiscard]] WORD GetStateColor(const ELogState LogState)
		{
			switch (LogState)
			{
			case ELogState::Info:
				return static_cast<WORD>(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
			case ELogState::Warning:
				return static_cast<WORD>(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
			case ELogState::Error:
			case ELogState::Fatal:
				return static_cast<WORD>(FOREGROUND_RED | FOREGROUND_INTENSITY);
			}

			return static_cast<WORD>(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
		}

		// Returns the console colors from before, so ResetLogColor can put them back
		[[nodiscard]] SavedColors SetLogColor(const ELogState LogState)
		{
			SavedColors Saved;
			const HANDLE pConsoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

			CONSOLE_SCREEN_BUFFER_INFO ConsoleInfo{};
			if(!GetConsoleScreenBufferInfo(pConsoleHandle, &ConsoleInfo))
			{
				// Output goes to a file or a pipe, not a console, so there is nothing to color
				return Saved;
			}

			Saved.IsSaved = true;
			Saved.Attributes = ConsoleInfo.wAttributes;

			// Keep the background the user already has, only the text color changes
			const WORD Background = static_cast<WORD>(ConsoleInfo.wAttributes &
				(BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY));
			SetConsoleTextAttribute(pConsoleHandle, static_cast<WORD>(GetStateColor(LogState) | Background));

			return Saved;
		}

		void ResetLogColor(const SavedColors& Saved)
		{
			if(!Saved.IsSaved)
			{
				return;
			}

			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), Saved.Attributes);
		}

#else
		// Colors are Windows only for now
		[[nodiscard]] SavedColors SetLogColor(const ELogState)
		{
			return SavedColors();
		}

		void ResetLogColor(const SavedColors&)
		{
		}
#endif

	}

	void Log(const ELogState LogState, const std::string_view Message, const std::source_location& Location)
	{
		const SavedColors Saved = SetLogColor(LogState);
		const std::string FileName = GetFileName(Location.file_name());
		const std::string_view OriginFolder = GetOriginName(Location.file_name());
		const std::string_view State = GetStateName(LogState);

		std::cout << "[" << OriginFolder << " - " <<
			State << " - " <<
			FileName << " - " <<
			Location.line() << "] " <<
			Message << std::endl;

		ResetLogColor(Saved);

	}
}
