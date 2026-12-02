#pragma once

namespace EngineZ
{
	class Vector2D final
	{
	public:

		static Vector2D ZERO;

		Vector2D();
		Vector2D(float XValue, float YValue);

		bool operator==(const Vector2D& OtherVector) const;
		bool operator!=(const Vector2D& OtherVector) const;

		Vector2D operator-() const;
		Vector2D operator*(float Scale) const;
		Vector2D operator/(float Scale) const;
		Vector2D& operator*=(float Scale);
		Vector2D& operator/=(float Scale);
		Vector2D operator-(const Vector2D& OtherVector) const;
		Vector2D operator+(const Vector2D& OtherVector) const;
		Vector2D operator-=(const Vector2D& OtherVector);
		Vector2D operator+=(const Vector2D& OtherVector);

		float GetX() const { return m_X; };
		float GetY() const { return m_Y; };

		void SetX(const float NewX) { m_X = NewX; };
		void SetY(const float NewY) { m_Y = NewY; };

	private:

		float m_X = 0.0f;
		float m_Y = 0.0f;

	};

}
