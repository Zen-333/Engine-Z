#pragma once

namespace EngineZ
{
	class Vector2 final
	{
	public:

		Vector2();
		Vector2(const float XValue, const float YValue);

	private:

		float X = 0.0f;
		float Y = 0.0f;

	};
}
