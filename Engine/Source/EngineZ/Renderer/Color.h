#pragma once

namespace EngineZ
{
	struct Color
	{
		float R = 0.0f;
		float G = 0.0f;
		float B = 0.0f;
		float A = 1.0f;
	};

	inline constexpr Color COLOR_WHITE{ 1.0f, 1.0f, 1.0f, 1.0f };
	inline constexpr Color COLOR_BLACK{ 0.0f, 0.0f, 0.0f, 1.0f };
	inline constexpr Color COLOR_RED{ 1.0f, 0.0f, 0.0f, 1.0f };
	inline constexpr Color COLOR_GREEN{ 0.0f, 1.0f, 0.0f, 1.0f };
	inline constexpr Color COLOR_BLUE{ 0.0f, 0.0f, 1.0f, 1.0f };
	inline constexpr Color COLOR_BROWN{ 0.5f, 0.3f, 0.1f, 1.0f };
	inline constexpr Color COLOR_OLIVE{ 0.5f, 0.5f, 0.0f, 1.0f };
	inline constexpr Color COLOR_CYAN{ 0.0f, 1.0f, 1.0f, 1.0f };
	inline constexpr Color COLOR_PURPLE{ 0.5f, 0.0f, 1.0f, 1.0f };

	[[nodiscard]] constexpr Color MakeColorFromByte(const unsigned char R, const unsigned char G,
		const unsigned char B, const unsigned char A = 255)
	{
		return { R / 255.0f, G / 255.0f, B / 255.0f, A / 255.0f };
	}
}
