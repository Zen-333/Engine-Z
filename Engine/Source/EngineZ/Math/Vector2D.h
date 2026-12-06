#pragma once

#include <EngineZ/Math/Math.h>

#include <cassert>
#include <cmath>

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
		/// Dividing by zero asserts in Debug. In Release the result holds infinity or NaN.
		[[nodiscard]] Vector2D operator/(const float Scale) const;
		[[nodiscard]] Vector2D operator-(const Vector2D& OtherVector) const;
		[[nodiscard]] Vector2D operator+(const Vector2D& OtherVector) const;

		Vector2D& operator*=(const float Scale);
		/// Dividing by zero asserts in Debug. In Release the result holds infinity or NaN.
		Vector2D& operator/=(const float Scale);
		Vector2D& operator-=(const Vector2D& OtherVector);
		Vector2D& operator+=(const Vector2D& OtherVector);

		[[nodiscard]] bool AreAlmostEqual(const Vector2D& OtherVector, const float Tolerance) const;

		// ---- GETTERS & SETTERS ----

		[[nodiscard]] constexpr float GetX() const { return m_X; }
		[[nodiscard]] constexpr float GetY() const { return m_Y; }

		void SetValueX(const float NewX) { m_X = NewX; }
		void SetValueY(const float NewY) { m_Y = NewY; }

		// ---- FUNCTIONALITY ----

		[[nodiscard]] float Magnitude() const;
		[[nodiscard]] float MagnitudeSquared() const;

		[[nodiscard]] float Distance(const Vector2D& OtherVector) const;

		/// Changes this vector to length 1. A zero vector stays zero.
		Vector2D& Normalize();
		/// Returns a copy with length 1 and leaves this vector alone. A zero vector gives zero.
		[[nodiscard]] Vector2D GetSafeNormal() const;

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
		return m_X == OtherVector.m_X && m_Y == OtherVector.m_Y;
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
		assert(Scale != 0.0f);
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
		assert(Scale != 0.0f);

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

	inline bool Vector2D::AreAlmostEqual(const Vector2D& OtherVector, const float Tolerance) const
	{
		return std::abs(m_X - OtherVector.m_X) <= Tolerance && std::abs(m_Y - OtherVector.m_Y) <= Tolerance;
	}

	// ---- FUNCTIONALITY ----

	inline float Vector2D::Magnitude() const
	{
		return std::sqrt(MagnitudeSquared());
	}

	inline float Vector2D::MagnitudeSquared() const
	{
		return (m_X * m_X) + (m_Y * m_Y);
	}

	inline float Vector2D::Distance(const Vector2D& OtherVector) const
	{
		return (OtherVector - *this).Magnitude();
	}

	inline Vector2D& Vector2D::Normalize()
	{
		const float Length = Magnitude();

		if (Length == 0.0f)
		{
			return *this;
		}

		m_X /= Length;
		m_Y /= Length;

		return *this;
	}

	inline Vector2D Vector2D::GetSafeNormal() const
	{
		Vector2D Result = *this;

		return Result.Normalize();
	}

	inline constexpr Vector2D Vector2D::ZERO{};
}
