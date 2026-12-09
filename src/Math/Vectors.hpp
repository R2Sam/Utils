#pragma once

#include "../Assert.hpp"

#ifdef RAYLIB
#include "raylib.h"
#endif

#include <cmath>
#include <cstddef>
#include <format>

template <typename T>
	requires(std::is_arithmetic_v<T>)
struct Vec2
{
	T x = 0;
	T y = 0;

	constexpr Vec2(T x = 0, T y = 0) noexcept :
	x(x),
	y(y)
	{
	}

#ifdef RAYLIB
	constexpr Vec2(Vector2 vector) noexcept :
	x(static_cast<T>(vector.x)),
	y(static_cast<T>(vector.y))
	{
	}
#endif

	[[nodiscard]] constexpr Vec2 operator+(Vec2 rhs) const noexcept
	{
		return Vec2(x + rhs.x, y + rhs.y);
	}

	[[nodiscard]] constexpr Vec2 operator-(Vec2 rhs) const noexcept
	{
		return Vec2(x - rhs.x, y - rhs.y);
	}

	[[nodiscard]] constexpr Vec2 operator+(T scalar) const noexcept
	{
		return Vec2(x + scalar, y + scalar);
	}

	[[nodiscard]] constexpr Vec2 operator-(T scalar) const noexcept
	{
		return Vec2(x - scalar, y - scalar);
	}

	[[nodiscard]] constexpr Vec2 operator*(T scalar) const noexcept
	{
		return Vec2(x * scalar, y * scalar);
	}

	friend constexpr Vec2 operator*(T scalar, Vec2 lhs) noexcept
	{
		return Vec2(lhs.x * scalar, lhs.y * scalar);
	}

	friend constexpr Vec2 operator+(T scalar, Vec2 rhs) noexcept
	{
		return Vec2(rhs.x + scalar, rhs.y + scalar);
	}

	friend constexpr Vec2 operator-(T scalar, Vec2 rhs) noexcept
	{
		return Vec2(scalar - rhs.x, scalar - rhs.y);
	}

	[[nodiscard]] constexpr Vec2 operator*(Vec2 rhs) const noexcept
	{
		return Vec2(x * rhs.x, y * rhs.y);
	}

	[[nodiscard]] constexpr Vec2 operator/(T scalar) const noexcept
	{
		Assert(scalar != 0, "Vector divide by 0");
		return Vec2(x / scalar, y / scalar);
	}

	[[nodiscard]] constexpr Vec2 operator-() const noexcept
	{
		return Vec2(-x, -y);
	}

	constexpr Vec2& operator+=(Vec2 rhs) noexcept
	{
		x += rhs.x;
		y += rhs.y;
		return *this;
	}

	constexpr Vec2& operator-=(Vec2 rhs) noexcept
	{
		x -= rhs.x;
		y -= rhs.y;
		return *this;
	}

	constexpr Vec2& operator+=(T scalar) noexcept
	{
		x += scalar;
		y += scalar;
		return *this;
	}

	constexpr Vec2& operator-=(T scalar) noexcept
	{
		x -= scalar;
		y -= scalar;
		return *this;
	}

	constexpr Vec2& operator*=(T scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		return *this;
	}

	constexpr Vec2& operator*=(Vec2 rhs) noexcept
	{
		x *= rhs.x;
		y *= rhs.y;
		return *this;
	}

	constexpr Vec2& operator/=(T scalar) noexcept
	{
		Assert(scalar != 0, "Vector divide by 0");
		x /= scalar;
		y /= scalar;
		return *this;
	}

	[[nodiscard]] constexpr bool operator<=>(const Vec2&) const = default;

	[[nodiscard]] constexpr T& operator[](std::size_t i) noexcept
	{
		return (&x)[i];
	}
	[[nodiscard]] constexpr const T& operator[](std::size_t i) const noexcept
	{
		return (&x)[i];
	}
	[[nodiscard]] constexpr T* Data() noexcept
	{
		return &x;
	}
	[[nodiscard]] constexpr const T* Data() const noexcept
	{
		return &x;
	}

#ifdef RAYLIB
	[[nodiscard]] constexpr Vector2 Raylib() const noexcept
	{
		return Vector2{static_cast<float>(x), static_cast<float>(y)};
	}
#endif

	[[nodiscard]] constexpr T Dot(Vec2 rhs) const noexcept
	{
		return (x * rhs.x) + (y * rhs.y);
	}

	[[nodiscard]] constexpr T Cross(Vec2 rhs) const noexcept
	{
		return (x * rhs.y) - (y * rhs.x);
	}

	[[nodiscard]] T Length() const noexcept
	{
		return std::sqrt((x * x) + (y * y));
	}

	[[nodiscard]] constexpr T LengthSqr() const noexcept
	{
		return (x * x) + (y * y);
	}

	[[nodiscard]] T Distance(Vec2 other) const noexcept
	{
		T dx = other.x - x;
		T dy = other.y - y;
		return std::sqrt((dx * dx) + (dy * dy));
	}

	[[nodiscard]] Vec2 Normalized() const noexcept
	{
		T len = Length();
		if (len > 0)
		{
			return Vec2(x / len, y / len);
		}
		return *this;
	}

	Vec2& Normalize() noexcept
	{
		*this = Normalized();
		return *this;
	}
};

template <typename T>
struct std::formatter<Vec2<T>>
{
	constexpr auto parse(std::format_parse_context& context) // NOLINT
	{
		return context.begin();
	}

	template <typename Context>
	auto format(const Vec2<T>& value, Context& context) const // NOLINT
	{
		return std::format_to(context.out(), "[{}, {}]", value.x, value.y);
	}
};

template <typename T>
	requires(std::is_arithmetic_v<T>)
struct alignas(16) Vec3
{
	T x = 0;
	T y = 0;
	T z = 0;

	constexpr Vec3(T x = 0, T y = 0, T z = 0) noexcept :
	x(x),
	y(y),
	z(z)
	{
	}

#ifdef RAYLIB
	constexpr Vec3(Vector3 vector) noexcept :
	x(static_cast<T>(vector.x)),
	y(static_cast<T>(vector.y)),
	z(static_cast<T>(vector.z))
	{
	}
#endif

	[[nodiscard]] constexpr Vec3 operator+(Vec3 rhs) const noexcept
	{
		return Vec3(x + rhs.x, y + rhs.y, z + rhs.z);
	}

	[[nodiscard]] constexpr Vec3 operator-(Vec3 rhs) const noexcept
	{
		return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
	}

	[[nodiscard]] constexpr Vec3 operator+(T scalar) const noexcept
	{
		return Vec3(x + scalar, y + scalar, z + scalar);
	}

	[[nodiscard]] constexpr Vec3 operator-(T scalar) const noexcept
	{
		return Vec3(x - scalar, y - scalar, z - scalar);
	}

	[[nodiscard]] constexpr Vec3 operator*(T scalar) const noexcept
	{
		return Vec3(x * scalar, y * scalar, z * scalar);
	}

	friend constexpr Vec3 operator*(T scalar, Vec3 lhs) noexcept
	{
		return Vec3(lhs.x * scalar, lhs.y * scalar, lhs.z * scalar);
	}

	friend constexpr Vec3 operator+(T scalar, Vec3 rhs) noexcept
	{
		return Vec3(rhs.x + scalar, rhs.y + scalar, rhs.z + scalar);
	}

	friend constexpr Vec3 operator-(T scalar, Vec3 rhs) noexcept
	{
		return Vec3(scalar - rhs.x, scalar - rhs.y, scalar - rhs.z);
	}

	[[nodiscard]] constexpr Vec3 operator*(Vec3 rhs) const noexcept
	{
		return Vec3(x * rhs.x, y * rhs.y, z * rhs.z);
	}

	[[nodiscard]] constexpr Vec3 operator/(T scalar) const noexcept
	{
		Assert(scalar != 0, "Vector divide by 0");
		return Vec3(x / scalar, y / scalar, z / scalar);
	}

	[[nodiscard]] constexpr Vec3 operator-() const noexcept
	{
		return Vec3(-x, -y, -z);
	}

	[[nodiscard]] constexpr bool operator<=>(const Vec3&) const = default;

	constexpr Vec3& operator+=(Vec3 rhs) noexcept
	{
		x += rhs.x;
		y += rhs.y;
		z += rhs.z;
		return *this;
	}

	constexpr Vec3& operator-=(Vec3 rhs) noexcept
	{
		x -= rhs.x;
		y -= rhs.y;
		z -= rhs.z;
		return *this;
	}

	constexpr Vec3& operator+=(T scalar) noexcept
	{
		x += scalar;
		y += scalar;
		z += scalar;
		return *this;
	}

	constexpr Vec3& operator-=(T scalar) noexcept
	{
		x -= scalar;
		y -= scalar;
		z -= scalar;
		return *this;
	}

	constexpr Vec3& operator*=(T scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		return *this;
	}

	constexpr Vec3& operator*=(Vec3 rhs) noexcept
	{
		x *= rhs.x;
		y *= rhs.y;
		z *= rhs.z;
		return *this;
	}

	constexpr Vec3& operator/=(T scalar) noexcept
	{
		Assert(scalar != 0, "Vector divide by 0");
		x /= scalar;
		y /= scalar;
		z /= scalar;
		return *this;
	}

	[[nodiscard]] constexpr T& operator[](std::size_t i) noexcept
	{
		return (&x)[i];
	}
	[[nodiscard]] constexpr const T& operator[](std::size_t i) const noexcept
	{
		return (&x)[i];
	}
	[[nodiscard]] constexpr T* Data() noexcept
	{
		return &x;
	}
	[[nodiscard]] constexpr const T* Data() const noexcept
	{
		return &x;
	}

#ifdef RAYLIB
	[[nodiscard]] constexpr Vector3 Raylib() const noexcept
	{
		return Vector3{static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
	}
#endif

	[[nodiscard]] constexpr T Dot(Vec3 rhs) const noexcept
	{
		return (x * rhs.x) + (y * rhs.y) + (z * rhs.z);
	}

	[[nodiscard]] constexpr Vec3 Cross(Vec3 rhs) const noexcept
	{
		return Vec3((y * rhs.z) - (z * rhs.y), (z * rhs.x) - (x * rhs.z), (x * rhs.y) - (y * rhs.x));
	}

	[[nodiscard]] T Length() const noexcept
	{
		return std::sqrt((x * x) + (y * y) + (z * z));
	}

	[[nodiscard]] constexpr T LengthSqr() const noexcept
	{
		return (x * x) + (y * y) + (z * z);
	}

	[[nodiscard]] T Distance(Vec3 other) const noexcept
	{
		T dx = other.x - x;
		T dy = other.y - y;
		T dz = other.z - z;
		return std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
	}

	[[nodiscard]] Vec3 Normalized() const noexcept
	{
		T len = Length();
		if (len > 0)
		{
			return Vec3(x / len, y / len, z / len);
		}
		return *this;
	}

	Vec3& Normalize() noexcept
	{
		*this = Normalized();
		return *this;
	}
};

template <typename T>
struct std::formatter<Vec3<T>>
{
	constexpr auto parse(std::format_parse_context& context) // NOLINT
	{
		return context.begin();
	}

	template <typename Context>
	auto format(const Vec3<T>& value, Context& context) const // NOLINT
	{
		return std::format_to(context.out(), "[{}, {}, {}]", value.x, value.y, value.z);
	}
};