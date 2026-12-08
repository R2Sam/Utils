#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "Math/Vectors.hpp"

#include <format>
#include <string>
#include <type_traits>

using Catch::Approx;

TEST_CASE("Vec2 default construction")
{
	Vec2<int> v;
	REQUIRE(v.x == 0);
	REQUIRE(v.y == 0);
}

TEST_CASE("Vec2 value construction")
{
	Vec2<int> v{3, 4};
	REQUIRE(v.x == 3);
	REQUIRE(v.y == 4);
}

TEST_CASE("Vec2 copy and assignment")
{
	Vec2<int> a{1, 2};
	Vec2<int> b = a;
	Vec2<int> c;
	c = a;
	REQUIRE(b == a);
	REQUIRE(c == a);
}

TEST_CASE("Vec2 addition and subtraction")
{
	const Vec2<int> a{1, 2};
	const Vec2<int> b{3, 4};
	REQUIRE((a + b) == Vec2<int>(4, 6));
	REQUIRE((b - a) == Vec2<int>(2, 2));
}

TEST_CASE("Vec2 scalar arithmetic")
{
	const Vec2<int> v{2, 3};
	REQUIRE((v + 1) == Vec2<int>(3, 4));
	REQUIRE((v - 1) == Vec2<int>(1, 2));
	REQUIRE((v * 2) == Vec2<int>(4, 6));
	REQUIRE((2 * v) == Vec2<int>(4, 6));
	REQUIRE((v / 2) == Vec2<int>(1, 1));
	REQUIRE((1 + v) == Vec2<int>(3, 4));
	REQUIRE((1 - v) == Vec2<int>(-1, -2));
}

TEST_CASE("Vec2 component-wise multiplication")
{
	const Vec2<int> a{2, 3};
	const Vec2<int> b{4, 5};
	REQUIRE((a * b) == Vec2<int>(8, 15));
}

TEST_CASE("Vec2 unary negation")
{
	const Vec2<int> v{1, -2};
	REQUIRE((-v) == Vec2<int>(-1, 2));
}

TEST_CASE("Vec2 compound assignment")
{
	Vec2<int> v{1, 2};

	SECTION("+=")
	{
		v += Vec2<int>{3, 4};
		REQUIRE(v == Vec2<int>(4, 6));
	}
	SECTION("-=")
	{
		v -= Vec2<int>{1, 1};
		REQUIRE(v == Vec2<int>(0, 1));
	}
	SECTION("+= scalar")
	{
		v += 10;
		REQUIRE(v == Vec2<int>(11, 12));
	}
	SECTION("-= scalar")
	{
		v -= 1;
		REQUIRE(v == Vec2<int>(0, 1));
	}
	SECTION("*= scalar")
	{
		v *= 3;
		REQUIRE(v == Vec2<int>(3, 6));
	}
	SECTION("/= scalar")
	{
		v /= 2;
		REQUIRE(v == Vec2<int>(0, 1));
	}
	SECTION("*= vec")
	{
		v *= Vec2<int>{2, 3};
		REQUIRE(v == Vec2<int>(2, 6));
	}
}

TEST_CASE("Vec2 equality")
{
	const Vec2<int> a{1, 2};
	const Vec2<int> b{1, 2};
	const Vec2<int> c{2, 1};
	REQUIRE(a == b);
	REQUIRE(a != c);
}

TEST_CASE("Vec2 element access")
{
	Vec2<int> v{10, 20};
	REQUIRE(v[0] == 10);
	REQUIRE(v[1] == 20);
	v[0] = 5;
	v[1] = 7;
	REQUIRE(v.x == 5);
	REQUIRE(v.y == 7);
}

TEST_CASE("Vec2 Data()")
{
	Vec2<int> v{1, 2};
	int* p = v.Data();
	REQUIRE(p[0] == 1);
	REQUIRE(p[1] == 2);
	p[0] = 9;
	REQUIRE(v.x == 9);
}

TEST_CASE("Vec2 Dot and Cross")
{
	const Vec2<int> a{1, 2};
	const Vec2<int> b{3, 4};
	REQUIRE(a.Dot(b) == 11);
	REQUIRE(a.Cross(b) == -2);
	REQUIRE(b.Cross(a) == 2);
}

TEST_CASE("Vec2 Length / LengthSqr / Distance")
{
	const Vec2<float> v{3, 4};
	REQUIRE(v.LengthSqr() == Approx(25.0f));
	REQUIRE(v.Length() == Approx(5.0f));

	const Vec2<float> a{0, 0};
	const Vec2<float> b{3, 4};
	REQUIRE(a.Distance(b) == Approx(5.0f));
	REQUIRE(b.Distance(a) == Approx(5.0f));
}

TEST_CASE("Vec2 Normalize")
{
	const Vec2<float> v{3, 4};
	const Vec2<float> n = v.Normalized();
	REQUIRE(n.x == Approx(0.6f));
	REQUIRE(n.y == Approx(0.8f));
	REQUIRE(n.LengthSqr() == Approx(1.0f));

	Vec2<float> m = v;
	m.Normalize();
	REQUIRE(m == n);
}

TEST_CASE("Vec2 Normalize of zero vector is zero")
{
	const Vec2<float> zero{0, 0};
	const Vec2<float> n = zero.Normalized();
	REQUIRE(n.x == 0.0f);
	REQUIRE(n.y == 0.0f);
}

TEST_CASE("Vec2 constexpr usage")
{
	constexpr Vec2<int> a{1, 2};
	constexpr Vec2<int> b = a + Vec2<int>{3, 4};
	static_assert(b.x == 4);
	static_assert(b.y == 6);
	static_assert(Vec2<int>{3, 4}.LengthSqr() == 25);
	static_assert(Vec2<int>{1, 2}.Dot(Vec2<int>{3, 4}) == 11);
	static_assert(Vec2<int>{1, 2}.Cross(Vec2<int>{3, 4}) == -2);
}

TEST_CASE("Vec2 formatting")
{
	const Vec2<int> v{1, 2};
	REQUIRE(std::format("{}", v) == "[1, 2]");
	REQUIRE(std::format("{}", Vec2<float>{1.5f, 2.5f}) == "[1.5, 2.5]");
}

TEST_CASE("Vec2 layout")
{
	static_assert(sizeof(Vec2<float>)  == 8);
	static_assert(sizeof(Vec2<double>) == 16);
	static_assert(sizeof(Vec2<int>)    == 8);
}

TEST_CASE("Vec3 default construction")
{
	Vec3<int> v;
	REQUIRE(v.x == 0);
	REQUIRE(v.y == 0);
	REQUIRE(v.z == 0);
}

TEST_CASE("Vec3 value construction")
{
	Vec3<int> v{1, 2, 3};
	REQUIRE(v.x == 1);
	REQUIRE(v.y == 2);
	REQUIRE(v.z == 3);
}

TEST_CASE("Vec3 arithmetic")
{
	const Vec3<int> a{1, 2, 3};
	const Vec3<int> b{4, 5, 6};
	REQUIRE((a + b) == Vec3<int>(5, 7, 9));
	REQUIRE((b - a) == Vec3<int>(3, 3, 3));
	REQUIRE((a * 2) == Vec3<int>(2, 4, 6));
	REQUIRE((2 * a) == Vec3<int>(2, 4, 6));
	REQUIRE((a / 2) == Vec3<int>(0, 1, 1));
	REQUIRE((-a) == Vec3<int>(-1, -2, -3));
	REQUIRE((a * b) == Vec3<int>(4, 10, 18));
}

TEST_CASE("Vec3 compound assignment")
{
	Vec3<int> v{1, 2, 3};
	v += Vec3<int>{1, 1, 1};
	REQUIRE(v == Vec3<int>(2, 3, 4));
	v -= Vec3<int>{2, 3, 4};
	REQUIRE(v == Vec3<int>(0, 0, 0));
	v += 1;
	REQUIRE(v == Vec3<int>(1, 1, 1));
	v *= 3;
	REQUIRE(v == Vec3<int>(3, 3, 3));
	v /= 3;
	REQUIRE(v == Vec3<int>(1, 1, 1));
}

TEST_CASE("Vec3 element access and Data")
{
	Vec3<int> v{10, 20, 30};
	REQUIRE(v[0] == 10);
	REQUIRE(v[1] == 20);
	REQUIRE(v[2] == 30);
	v[1] = 99;
	REQUIRE(v.y == 99);
	REQUIRE(v.Data()[2] == 30);
}

TEST_CASE("Vec3 Dot and Cross")
{
	const Vec3<int> a{1, 0, 0};
	const Vec3<int> b{0, 1, 0};
	const Vec3<int> c{0, 0, 1};

	REQUIRE(a.Dot(a) == 1);
	REQUIRE(a.Dot(b) == 0);
	REQUIRE(a.Cross(b) == c);
	REQUIRE(b.Cross(a) == -c);
	REQUIRE(a.Cross(a) == Vec3<int>(0, 0, 0));
}

TEST_CASE("Vec3 Length / Distance")
{
	const Vec3<float> v{2, 3, 6};
	REQUIRE(v.LengthSqr() == Approx(49.0f));
	REQUIRE(v.Length()    == Approx(7.0f));

	const Vec3<float> a{0, 0, 0};
	REQUIRE(a.Distance(v) == Approx(7.0f));
}

TEST_CASE("Vec3 Normalize")
{
	const Vec3<float> v{2, 3, 6};
	const Vec3<float> n = v.Normalized();
	REQUIRE(n.LengthSqr() == Approx(1.0f));
	REQUIRE(n.x == Approx(2.0f / 7.0f));
	REQUIRE(n.y == Approx(3.0f / 7.0f));
	REQUIRE(n.z == Approx(6.0f / 7.0f));
}

TEST_CASE("Vec3 constexpr usage")
{
	constexpr Vec3<int> a{1, 2, 3};
	constexpr Vec3<int> b = a * 2;
	static_assert(b.x == 2);
	static_assert(b.z == 6);
	static_assert(Vec3<int>{1, 0, 0}.Dot(Vec3<int>{1, 0, 0}) == 1);
	static_assert(Vec3<int>{1, 2, 3}.LengthSqr() == 14);
}

TEST_CASE("Vec3 formatting")
{
	REQUIRE(std::format("{}", Vec3<int>{1, 2, 3}) == "[1, 2, 3]");
}

TEST_CASE("Vec3 layout and alignment")
{
	static_assert(sizeof(Vec3<float>)  == 16);
	static_assert(alignof(Vec3<float>) == 16);
	static_assert(sizeof(Vec3<double>) == 32);
	static_assert(alignof(Vec3<double>) == 16);
}

TEST_CASE("Vec2 / Vec3 divide-by-zero assert", "[.asserts]")
{
	Vec2<int> v{1, 2};
	REQUIRE_THROWS(v / 0);
}

TEST_CASE("Vec3 divide-by-zero assert", "[.asserts]")
{
	Vec3<int> v{1, 2, 3};
	REQUIRE_THROWS(v / 0);
}