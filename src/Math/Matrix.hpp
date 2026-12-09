#pragma once

#include "../Assert.hpp"
#include "Vectors.hpp"

#ifdef RAYLIB
#include "raylib.h"
#endif

#include <array>
#include <cmath>
#include <cstddef>
#include <format>
#include <initializer_list>
#include <type_traits>
#include <utility>

template <typename T, std::size_t N>
struct VecOf
{
};

template <typename T>
struct VecOf<T, 2>
{
	using Type = Vec2<T>;
};

template <typename T>
struct VecOf<T, 3>
{
	using Type = Vec3<T>;
};

template <typename T, std::size_t N>
using VecOfT = typename VecOf<T, N>::Type;

template <typename T, std::size_t R, std::size_t C>
	requires(std::is_arithmetic_v<T> && R >= 1 && C >= 1)
struct Mat
{
	std::array<std::array<T, C>, R> m{};

	constexpr Mat() = default;

	constexpr Mat(std::initializer_list<std::initializer_list<T>> rows)
	{
		Assert(rows.size() == R, "Matrix initializer has incorrect row count");

		std::size_t rowIndex = 0;
		for (const auto& row : rows)
		{
			Assert(row.size() == C, "Matrix initializer has incorrect column count");

			std::size_t columnIndex = 0;
			for (const T value : row)
			{
				m[rowIndex][columnIndex++] = value;
			}
			++rowIndex;
		}
	}

	[[nodiscard]] static constexpr Mat Identity() noexcept
		requires(R == C)
	{
		Mat result;
		for (std::size_t i = 0; i < R; ++i)
		{
			result.m[i][i] = T(1);
		}
		return result;
	}

	[[nodiscard]] static constexpr Mat Diagonal(T diagonal) noexcept
		requires(R == C)
	{
		Mat result;
		for (std::size_t i = 0; i < R; ++i)
		{
			result.m[i][i] = diagonal;
		}
		return result;
	}

	[[nodiscard]] constexpr T& operator()(std::size_t row, std::size_t col) noexcept
	{
		Assert(row < R && col < C, "Matrix index out of bounds");
		return m[row][col];
	}

	[[nodiscard]] constexpr const T& operator()(std::size_t row, std::size_t col) const noexcept
	{
		Assert(row < R && col < C, "Matrix index out of bounds");
		return m[row][col];
	}

	[[nodiscard]] constexpr std::array<T, C>& operator[](std::size_t row) noexcept
	{
		Assert(row < R, "Matrix row index out of bounds");
		return m[row];
	}

	[[nodiscard]] constexpr const std::array<T, C>& operator[](std::size_t row) const noexcept
	{
		Assert(row < R, "Matrix row index out of bounds");
		return m[row];
	}

	[[nodiscard]] constexpr T* Data() noexcept
	{
		return m[0].data();
	}

	[[nodiscard]] constexpr const T* Data() const noexcept
	{
		return m[0].data();
	}

	[[nodiscard]] constexpr Mat operator+(Mat rhs) const noexcept
	{
		Mat result;
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				result.m[i][j] = m[i][j] + rhs.m[i][j];
			}
		}
		return result;
	}

	[[nodiscard]] constexpr Mat operator-(Mat rhs) const noexcept
	{
		Mat result;
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				result.m[i][j] = m[i][j] - rhs.m[i][j];
			}
		}
		return result;
	}

	[[nodiscard]] constexpr Mat operator*(T scalar) const noexcept
	{
		Mat result;
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				result.m[i][j] = m[i][j] * scalar;
			}
		}
		return result;
	}

	friend constexpr Mat operator*(T scalar, Mat lhs) noexcept
	{
		return lhs * scalar;
	}

	[[nodiscard]] constexpr Mat operator/(T scalar) const noexcept
	{
		Assert(scalar != T(0), "Matrix divide by 0");
		Mat result;
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				result.m[i][j] = m[i][j] / scalar;
			}
		}
		return result;
	}

	template <std::size_t P>
	[[nodiscard]] constexpr Mat<T, R, P> operator*(const Mat<T, C, P>& rhs) const noexcept
	{
		Mat<T, R, P> result;
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < P; ++j)
			{
				T sum = T(0);
				for (std::size_t k = 0; k < C; ++k)
				{
					sum += m[i][k] * rhs.m[k][j];
				}
				result.m[i][j] = sum;
			}
		}
		return result;
	}

	[[nodiscard]] constexpr Mat operator-() const noexcept
	{
		Mat result;
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				result.m[i][j] = -m[i][j];
			}
		}
		return result;
	}

	constexpr Mat& operator+=(Mat rhs) noexcept
	{
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				m[i][j] += rhs.m[i][j];
			}
		}
		return *this;
	}

	constexpr Mat& operator-=(Mat rhs) noexcept
	{
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				m[i][j] -= rhs.m[i][j];
			}
		}
		return *this;
	}

	constexpr Mat& operator*=(T scalar) noexcept
	{
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				m[i][j] *= scalar;
			}
		}
		return *this;
	}

	constexpr Mat& operator/=(T scalar) noexcept
	{
		Assert(scalar != T(0), "Matrix divide by 0");
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				m[i][j] /= scalar;
			}
		}
		return *this;
	}

	constexpr Mat& operator*=(Mat<T, C, C> rhs) noexcept
	{
		*this = *this * rhs;
		return *this;
	}

	[[nodiscard]] constexpr auto operator<=>(const Mat&) const = default;

	[[nodiscard]] constexpr Mat<T, C, R> Transposed() const noexcept
	{
		Mat<T, C, R> result;
		for (std::size_t i = 0; i < R; ++i)
		{
			for (std::size_t j = 0; j < C; ++j)
			{
				result.m[j][i] = m[i][j];
			}
		}
		return result;
	}

	constexpr Mat& Transpose() noexcept
		requires(R == C)
	{
		*this = Transposed();
		return *this;
	}

	[[nodiscard]] constexpr T Trace() const noexcept
		requires(R == C)
	{
		T sum = T(0);
		for (std::size_t i = 0; i < R; ++i)
		{
			sum += m[i][i];
		}
		return sum;
	}

	[[nodiscard]] constexpr T Determinant() const noexcept
		requires(R == C)
	{
		if constexpr (R == 1)
		{
			return m[0][0];
		}
		else if constexpr (R == 2)
		{
			return (m[0][0] * m[1][1]) - (m[0][1] * m[1][0]);
		}
		else if constexpr (R == 3)
		{
			return (m[0][0] * ((m[1][1] * m[2][2]) - (m[1][2] * m[2][1]))) -
			(m[0][1] * ((m[1][0] * m[2][2]) - (m[1][2] * m[2][0]))) +
			(m[0][2] * ((m[1][0] * m[2][1]) - (m[1][1] * m[2][0])));
		}
		else
		{
			T det = T(0);
			for (std::size_t j = 0; j < R; ++j)
			{
				Mat<T, R - 1, C - 1> minor;
				for (std::size_t r = 1; r < R; ++r)
				{
					std::size_t mc = 0;
					for (std::size_t c = 0; c < C; ++c)
					{
						if (c == j)
							continue;
						minor.m[r - 1][mc++] = m[r][c];
					}
				}
				const T sign = (j % 2 == 0) ? T(1) : T(-1);
				det += sign * m[0][j] * minor.Determinant();
			}
			return det;
		}
	}

	[[nodiscard]] Mat Inverted() const
		requires(R == C && std::is_floating_point_v<T>)
	{
		Mat aug = *this;
		Mat inv = Identity();

		for (std::size_t i = 0; i < R; ++i)
		{
			std::size_t pivot = i;
			T maxVal = AbsVal(aug.m[i][i]);
			for (std::size_t r = i + 1; r < R; ++r)
			{
				const T v = AbsVal(aug.m[r][i]);
				if (v > maxVal)
				{
					maxVal = v;
					pivot = r;
				}
			}
			Assert(maxVal > T(0), "Matrix is singular");

			if (pivot != i)
			{
				std::swap(aug.m[i], aug.m[pivot]);
				std::swap(inv.m[i], inv.m[pivot]);
			}

			const T diag = aug.m[i][i];
			for (std::size_t c = 0; c < C; ++c)
			{
				aug.m[i][c] /= diag;
				inv.m[i][c] /= diag;
			}

			for (std::size_t r = 0; r < R; ++r)
			{
				if (r == i)
					continue;
				const T factor = aug.m[r][i];
				if (factor == T(0))
					continue;
				for (std::size_t c = 0; c < C; ++c)
				{
					aug.m[r][c] -= factor * aug.m[i][c];
					inv.m[r][c] -= factor * inv.m[i][c];
				}
			}
		}

		return inv;
	}

	Mat& Invert()
		requires(R == C && std::is_floating_point_v<T>)
	{
		*this = Inverted();
		return *this;
	}

private:

	[[nodiscard]] static constexpr T AbsVal(T v) noexcept
	{
		return v < T(0) ? -v : v;
	}
};

template <typename T, std::size_t R, std::size_t C>
struct std::formatter<Mat<T, R, C>>
{
	constexpr auto parse(std::format_parse_context& context) // NOLINT
	{
		return context.begin();
	}

	template <typename Context>
	auto format(const Mat<T, R, C>& value, Context& context) const // NOLINT
	{
		auto out = context.out();
		out = std::format_to(out, "[");
		for (std::size_t i = 0; i < R; ++i)
		{
			if (i > 0)
			{
				out = std::format_to(out, ", ");
			}
			out = std::format_to(out, "[");
			for (std::size_t j = 0; j < C; ++j)
			{
				if (j > 0)
				{
					out = std::format_to(out, ", ");
				}
				out = std::format_to(out, "{}", value.m[i][j]);
			}
			out = std::format_to(out, "]");
		}
		return std::format_to(out, "]");
	}
};

template <typename T, std::size_t R, std::size_t C, typename V>
	requires((R == 2 || R == 3) && (C == 2 || C == 3) && std::is_same_v<V, VecOfT<T, C>>)
[[nodiscard]] constexpr VecOfT<T, R> operator*(const Mat<T, R, C>& mat, V v) noexcept
{
	VecOfT<T, R> result;
	for (std::size_t i = 0; i < R; ++i)
	{
		T sum = T(0);
		for (std::size_t j = 0; j < C; ++j)
		{
			sum += mat.m[i][j] * v[j];
		}
		result[i] = sum;
	}
	return result;
}

template <typename T, std::size_t R, std::size_t C, typename V>
	requires((R == 2 || R == 3) && (C == 2 || C == 3) && std::is_same_v<V, VecOfT<T, R>>)
[[nodiscard]] constexpr VecOfT<T, C> operator*(V v, const Mat<T, R, C>& mat) noexcept
{
	VecOfT<T, C> result;
	for (std::size_t j = 0; j < C; ++j)
	{
		T sum = T(0);
		for (std::size_t i = 0; i < R; ++i)
		{
			sum += v[i] * mat.m[i][j];
		}
		result[j] = sum;
	}
	return result;
}