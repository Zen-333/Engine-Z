#pragma once

#include <cmath>

namespace EngineZ
{
	namespace Math
	{
		inline constexpr float FLOAT_TOLERANCE = 0.0001f;

		/// Compares two floats with a fixed tolerance.
		/// Fine for values near 0 to 1000, not for huge values.
		[[nodiscard]] inline bool AreFloatsEqual(const float A, const float B)
		{
			return std::abs(A - B) <= FLOAT_TOLERANCE;
		}

	}
}
