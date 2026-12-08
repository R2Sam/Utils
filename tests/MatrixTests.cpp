#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "Math/Matrix.hpp"
#include "Math/Vectors.hpp"

#include <format>
#include <string>

using Catch::Approx;

using Mat2i = Mat<int, 2, 2>;
using Mat3i = Mat<int, 3, 3>;
using Mat2f = Mat<float, 2, 2>;
using Mat3f = Mat<float, 3, 3>;

TEST_CASE("Mat default construction is zero")
{
	Mat2i m;
	for (std::size_t i = 0; i < 2; ++i)
		for (std::size_t j = 0; j < 2; ++j)
			REQUIRE(m.m[i][j] == 0);
}

TEST_CASE("Mat initializer-list construction")
{
	Mat2i m = {{1, 2},
	              {3, 4}};
	REQUIRE(m(0, 0) == 1);
	REQUIRE(m(0, 1) == 2);
	REQUIRE(m(1, 0) == 3);
	REQUIRE(m(1, 1) == 4);
}

TEST_CASE("Mat Identity")
{
	const Mat3i i = Mat3i::Identity();
	for (std::size_t r = 0; r < 3; ++r)
		for (std::size_t c = 0; c < 3; ++c)
			REQUIRE(i(r, c) == (r == c ? 1 : 0));
}

TEST_CASE("Mat Diagonal")
{
	const Mat3i d = Mat3i::Diagonal(7);
	REQUIRE(d(0, 0) == 7);
	REQUIRE(d(1, 1) == 7);
	REQUIRE(d(2, 2) == 7);
	REQUIRE(d(0, 1) == 0);
	REQUIRE(d(1, 2) == 0);
}

TEST_CASE("Mat element access")
{
	Mat2i m;
	m(0, 0) = 1;
	m(1, 1) = 2;
	REQUIRE(m(0, 0) == 1);
	REQUIRE(m(1, 1) == 2);

	m[0] = {10, 20};
	REQUIRE(m(0, 0) == 10);
	REQUIRE(m(0, 1) == 20);
}

TEST_CASE("Mat Data()")
{
	Mat2i m = {{1, 2}, {3, 4}};
	int* p = m.Data();
	REQUIRE(p[0] == 1);
	REQUIRE(p[1] == 2);
	REQUIRE(p[2] == 3);
	REQUIRE(p[3] == 4);
}

TEST_CASE("Mat addition and subtraction")
{
	const Mat2i a = {{1, 2}, {3, 4}};
	const Mat2i b = {{5, 6}, {7, 8}};
	REQUIRE((a + b) == Mat2i{{6, 8}, {10, 12}});
	REQUIRE((b - a) == Mat2i{{4, 4}, {4, 4}});
}

TEST_CASE("Mat scalar operations")
{
	const Mat2i a = {{1, 2}, {3, 4}};
	REQUIRE((a * 2) == Mat2i{{2, 4}, {6, 8}});
	REQUIRE((2 * a) == Mat2i{{2, 4}, {6, 8}});
	REQUIRE((a / 2) == Mat2i{{0, 1}, {1, 2}});
	REQUIRE((-a) == Mat2i{{-1, -2}, {-3, -4}});
}

TEST_CASE("Mat compound assignment")
{
	Mat2i a = {{1, 2}, {3, 4}};
	a += Mat2i{{1, 1}, {1, 1}};
	REQUIRE(a == Mat2i{{2, 3}, {4, 5}});
	a -= Mat2i{{2, 3}, {4, 5}};
	REQUIRE(a == Mat2i{{0, 0}, {0, 0}});
	a += Mat2i::Identity();
	a *= 3;
	REQUIRE(a == Mat2i::Diagonal(3));
	a /= 3;
	REQUIRE(a == Mat2i::Identity());
}

TEST_CASE("Mat 2x2 multiplication")
{
	const Mat2i a = {{1, 2}, {3, 4}};
	const Mat2i b = {{5, 6}, {7, 8}};
	const Mat2i c = a * b;
	REQUIRE(c == Mat2i{{19, 22}, {43, 50}});
}

TEST_CASE("Mat 3x3 multiplication")
{
	const Mat3i a = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
	const Mat3i b = Mat3i::Identity();
	REQUIRE((a * b) == a);
	REQUIRE((b * a) == a);
}

TEST_CASE("Mat non-square multiplication")
{
	const Mat<int, 2, 3> a = {{1, 2, 3},
	                             {4, 5, 6}};
	const Mat<int, 3, 2> b = {{7,  8},
	                             {9,  10},
	                             {11, 12}};
	const Mat<int, 2, 2> c = a * b;
	REQUIRE(c == Mat<int, 2, 2>{{58, 64},
	                              {139, 154}});
}

TEST_CASE("Mat *= matrix")
{
	Mat2i a = {{1, 2}, {3, 4}};
	a *= Mat2i::Identity();
	REQUIRE(a == Mat2i{{1, 2}, {3, 4}});
	a *= Mat2i{{2, 0}, {0, 2}};
	REQUIRE(a == Mat2i{{2, 4}, {6, 8}});
}

TEST_CASE("Mat Transposed")
{
	const Mat<int, 2, 3> a = {{1, 2, 3},
	                             {4, 5, 6}};
	const Mat<int, 3, 2> t = a.Transposed();
	REQUIRE(t == Mat<int, 3, 2>{{1, 4},
	                              {2, 5},
	                              {3, 6}});
}

TEST_CASE("Mat Transpose in place (square)")
{
	Mat2i a = {{1, 2}, {3, 4}};
	a.Transpose();
	REQUIRE(a == Mat2i{{1, 3}, {2, 4}});
}

TEST_CASE("Mat Trace")
{
	const Mat3i m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
	REQUIRE(m.Trace() == 15);
	REQUIRE(Mat3i::Identity().Trace() == 3);
}

TEST_CASE("Mat Determinant 1x1")
{
	const Mat<int, 1, 1> m = {{7}};
	REQUIRE(m.Determinant() == 7);
}

TEST_CASE("Mat Determinant 2x2")
{
	const Mat2i m = {{1, 2}, {3, 4}};
	REQUIRE(m.Determinant() == -2);
	REQUIRE(Mat2i::Identity().Determinant() == 1);
}

TEST_CASE("Mat Determinant 3x3")
{
	const Mat3i m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 10}};
	REQUIRE(m.Determinant() == -3);
	REQUIRE(Mat3i::Identity().Determinant() == 1);
	REQUIRE(Mat3i::Diagonal(3).Determinant() == 27);
}

TEST_CASE("Mat Determinant 4x4")
{
	Mat<int, 4, 4> m = {{1, 0, 0, 0},
	                       {0, 2, 0, 0},
	                       {0, 0, 3, 0},
	                       {0, 0, 0, 4}};
	REQUIRE(m.Determinant() == 24);

	Mat<int, 4, 4> singular;
	REQUIRE(singular.Determinant() == 0);
}

TEST_CASE("Mat Determinant is constexpr")
{
	constexpr Mat<int, 2, 2> m = {{1, 2}, {3, 4}};
	static_assert(m.Determinant() == -2);
}

TEST_CASE("Mat Inverted 2x2")
{
	const Mat2f a = {{4, 7},
	                    {2, 6}};
	const Mat2f inv = a.Inverted();

	REQUIRE(inv(0, 0) == Approx(0.6f));
	REQUIRE(inv(0, 1) == Approx(-0.7f));
	REQUIRE(inv(1, 0) == Approx(-0.2f));
	REQUIRE(inv(1, 1) == Approx(0.4f));

	const Mat2f id = a * inv;
	REQUIRE(id(0, 0) == Approx(1.0f));
	REQUIRE(id(0, 1) == Approx(0.0f));
	REQUIRE(id(1, 0) == Approx(0.0f));
	REQUIRE(id(1, 1) == Approx(1.0f));
}

TEST_CASE("Mat Inverted 3x3")
{
	const Mat3f a = {{2, -1,  0},
	                    {-1,  2, -1},
	                    {0, -1,  2}};
	const Mat3f inv = a.Inverted();
	const Mat3f id = a * inv;

	for (std::size_t i = 0; i < 3; ++i)
	{
		for (std::size_t j = 0; j < 3; ++j)
		{
			const float expected = (i == j) ? 1.0f : 0.0f;
			REQUIRE(id(i, j) == Approx(expected).margin(1e-5f));
		}
	}
}

TEST_CASE("Mat Invert in place")
{
	Mat3f a = {{4, 7, 2},
	             {3, 6, 1},
	             {2, 5, 3}};
	const Mat3f original = a;
	a.Invert();
	const Mat3f id = original * a;
	for (std::size_t i = 0; i < 3; ++i)
		for (std::size_t j = 0; j < 3; ++j)
			REQUIRE(id(i, j) == Approx(i == j ? 1.0f : 0.0f).margin(1e-5f));
}

TEST_CASE("Mat Mat * Vec2 (2x2)")
{
	const Mat2i m = {{2, 1},
	                    {1, 3}};
	const Vec2<int> v{4, 5};
	REQUIRE((m * v) == Vec2<int>(13, 19));
}

TEST_CASE("Mat Vec2 * Mat (2x2)")
{
	const Mat2i m = {{2, 1},
	                    {1, 3}};
	const Vec2<int> v{4, 5};
	REQUIRE((v * m) == Vec2<int>(13, 19));
}

TEST_CASE("Mat Mat * Vec3 (3x3)")
{
	const Mat3i m = {{1, 0, 0},
	                    {0, 1, 0},
	                    {0, 0, 2}};
	const Vec3<int> v{1, 2, 3};
	REQUIRE((m * v) == Vec3<int>(1, 2, 6));
}

TEST_CASE("Mat non-square Mat * Vec (2x3)")
{
	const Mat<int, 2, 3> m = {{1, 2, 3},
	                             {4, 5, 6}};
	const Vec3<int> v{1, 1, 1};
	const Vec2<int> r = m * v;
	REQUIRE(r == Vec2<int>(6, 15));
}

TEST_CASE("Mat non-square Vec * Mat (3x2)")
{
	const Mat<int, 3, 2> m = {{1, 4},
	                             {2, 5},
	                             {3, 6}};
	const Vec3<int> v{1, 1, 1};
	const Vec2<int> r = v * m;
	REQUIRE(r == Vec2<int>(6, 15));
}

TEST_CASE("Mat formatting")
{
	const Mat2i m = {{1, 2}, {3, 4}};
	REQUIRE(std::format("{}", m) == "[[1, 2], [3, 4]]");

	const Mat3i i = Mat3i::Identity();
	REQUIRE(std::format("{}", i) == "[[1, 0, 0], [0, 1, 0], [0, 0, 1]]");
}

TEST_CASE("Mat element access out of bounds asserts", "[.asserts]")
{
	Mat2i m;
	REQUIRE_THROWS(m(5, 0));
	REQUIRE_THROWS(m(0, 5));
	REQUIRE_THROWS(m[5]);
}

TEST_CASE("Mat divide-by-zero asserts", "[.asserts]")
{
	const Mat2i m;
	REQUIRE_THROWS(m / 0);
}