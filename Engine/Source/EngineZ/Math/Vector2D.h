#pragma once

#include <EngineZ/Math/Math.h>

namespace EngineZ
{
	class Vector2D final
	{
	public:

		static const Vector2D ZERO;

		// ---- LIFECYCLE ----

		constexpr Vector2D() = default;
		constexpr Vector2D(const float XValue, const float YValue);

		// ---- OPERATORS ----

		[[nodiscard]] bool operator==(const Vector2D& OtherVector) const;

		[[nodiscard]] Vector2D operator-() const;
		[[nodiscard]] Vector2D operator*(const float Scale) const;
		/// Dividing by zero is not checked. The result holds infinity or NaN.
		[[nodiscard]] Vector2D operator/(const float Scale) const;
		[[nodiscard]] Vector2D operator-(const Vector2D& OtherVector) const;
		[[nodiscard]] Vector2D operator+(const Vector2D& OtherVector) const;

		Vector2D& operator*=(const float Scale);
		/// Dividing by zero is not checked. The result holds infinity or NaN.
		Vector2D& operator/=(const float Scale);
		Vector2D& operator-=(const Vector2D& OtherVector);
		Vector2D& operator+=(const Vector2D& OtherVector);

		// ---- GETTERS & SETTERS ----

		[[nodiscard]] constexpr float GetValueX() const { return m_X; }
		[[nodiscard]] constexpr float GetValueY() const { return m_Y; }

		void SetValueX(const float NewX) { m_X = NewX; }
		void SetValueY(const float NewY) { m_Y = NewY; }

		// ---- FUNCTIONALITY ----


	private:

		float m_X = 0.0f;
		float m_Y = 0.0f;

	};

	// ---- LIFECYCLE ----

	constexpr Vector2D::Vector2D(const float XValue, const float YValue) : m_X(XValue), m_Y(YValue)
	{
	}

	// ---- OPERATORS ----

	inline bool Vector2D::operator==(const Vector2D& OtherVector) const
	{
		return Math::AreFloatsEqual(m_X, OtherVector.m_X) && Math::AreFloatsEqual(m_Y, OtherVector.m_Y);
	}

	inline Vector2D Vector2D::operator-() const
	{
		return Vector2D(-m_X, -m_Y);
	}

	inline Vector2D Vector2D::operator*(const float Scale) const
	{
		return Vector2D(m_X * Scale, m_Y * Scale);
	}

	inline Vector2D Vector2D::operator/(const float Scale) const
	{
		return Vector2D(m_X / Scale, m_Y / Scale);
	}

	inline Vector2D Vector2D::operator-(const Vector2D& OtherVector) const
	{
		return Vector2D(m_X - OtherVector.m_X, m_Y - OtherVector.m_Y);
	}

	inline Vector2D Vector2D::operator+(const Vector2D& OtherVector) const
	{
		return Vector2D(m_X + OtherVector.m_X, m_Y + OtherVector.m_Y);
	}

	inline Vector2D& Vector2D::operator*=(const float Scale)
	{
		m_X *= Scale;
		m_Y *= Scale;

		return *this;
	}

	inline Vector2D& Vector2D::operator/=(const float Scale)
	{
		m_X /= Scale;
		m_Y /= Scale;

		return *this;
	}

	inline Vector2D& Vector2D::operator-=(const Vector2D& OtherVector)
	{
		m_X -= OtherVector.m_X;
		m_Y -= OtherVector.m_Y;

		return *this;
	}

	inline Vector2D& Vector2D::operator+=(const Vector2D& OtherVector)
	{
		m_X += OtherVector.m_X;
		m_Y += OtherVector.m_Y;

		return *this;
	}

	inline constexpr Vector2D Vector2D::ZERO{};
}
