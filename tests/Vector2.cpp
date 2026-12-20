#define _HTEST_LIB gtypes
#define _HTEST_CLASS Vector2
#include <math.h>
#include <type_traits>

#include <gtypes/Vector2.h>
#include <htest/htest.h>

#define E_TOLRANCE 0.0001f

// length() of gvec2i and gvec2d converts the sum of squares to float (C4244, docs-llm/vectors.md); optimized builds see the division by
// 0.0f and the float overflow in length() that cases check on purpose (C4723, C4756)
#ifdef _MSC_VER
#pragma warning(disable : 4244 4723 4756)
#endif

//static float _habs(float value)
//{
//	return value >= 0.0f ? value : -value;
//}
//
//static bool _heqf(float a, float b, float tolerance = E_TOLRANCE)
//{
//	return (habs(a - b) < tolerance);
//}

static bool vec2eqf(const gvec2f& v1, const gvec2f& v2)
{
	return (heqf(v1.x, v2.x) && heqf(v1.y, v2.y));
}

HTEST_SUITE_BEGIN

HTEST_CASE(assignment)
{
	gvec2f v(1, 2);
	HTEST_ASSERT(v.x == 1 && v.y == 2, "constructor assignment");
	v.set(2, 3);
	HTEST_ASSERT(v.x == 2 && v.y == 3, "set()");
}

HTEST_CASE(addition)
{
	gvec2f v1(1, 2), v2(2, 3);
	gvec2f v3 = v1 + v2;
	HTEST_ASSERT(v3.x == 3 && v3.y == 5, "");
}

HTEST_CASE(zeroLength)
{
	gvec2f v(0, 0);
	HTEST_ASSERT(v.isNull(), "");
}

HTEST_CASE(length)
{
	gvec2f v(2, 0);
	HTEST_ASSERT(v.length() == 2, "");
}

HTEST_CASE(squaredLength)
{
	gvec2f v(2, 2);
	HTEST_ASSERT(v.squaredLength() == 8, "");
}

HTEST_CASE(angle)
{
	gvec2f v(1, 0);
	HTEST_ASSERT(v.angle() == 0, "");
}

HTEST_CASE(normalize)
{
	gvec2f v1(2, 0);
	gvec2f v2(1, 0);
	v1.normalize();
	HTEST_ASSERT(v1 == v2, "");
}

HTEST_CASE(normalized)
{
	gvec2f v1(2, 0);
	gvec2f v2(1, 0);
	HTEST_ASSERT(v1.normalized() == v2, "");
}

HTEST_CASE(rotate)
{
	gvec2f v1(1, 0);
	gvec2f v2(0, 1);
	v1.rotate(90);
	HTEST_ASSERT(vec2eqf(v1, v2), "");
}

HTEST_CASE(rotated)
{
	gvec2f v1(1, 0);
	gvec2f v2(0, 1);
	HTEST_ASSERT(vec2eqf(v1.rotated(90), v2), "");
}

HTEST_CASE(dot)
{
	gvec2f v1(1, 0);
	gvec2f v2(0.5, 0.5);
	float dot = v2.dot(v1);
	HTEST_ASSERT(heqf(dot, v1.x * v2.x + v1.y * v2.y), "");
}

HTEST_CASE(negation)
{
	gvec2f v(3, 4);
	v = -v;
	HTEST_ASSERT(v.x == -3 && v.y == -4, "");
}

HTEST_CASE(substraction)
{
	gvec2f v1(3, 4);
	gvec2f v2(1, 2);
	gvec2f v = v1 - v2;
	HTEST_ASSERT(v.x == 2 && v.y == 2, "");
}

HTEST_CASE(multiplicationVector)
{
	gvec2f v1(1, 2);
	gvec2f v2(2, 4);
	gvec2f v = v1*v2;
	HTEST_ASSERT(v.x == 2 && v.y == 8, "");
}

HTEST_CASE(divisionVector)
{
	gvec2f v1(4, 6);
	gvec2f v2(2, 3);
	gvec2f v = v1 / v2;
	HTEST_ASSERT(v.x == 2 && v.y == 2, "");
}

HTEST_CASE(multiplication)
{
	gvec2f v(1, 2);
	v = v * 2;
	HTEST_ASSERT(v.x == 2 && v.y == 4, "");
}

HTEST_CASE(division)
{
	gvec2f v(4, 8);
	v = v / 2;
	HTEST_ASSERT(v.x == 2 && v.y == 4, "");
}

HTEST_CASE(additionAssign)
{
	gvec2f v1(1, 2), v2(2, 3);
	v1 += v2;
	HTEST_ASSERT(v1.x == 3 && v1.y == 5, "");
}

HTEST_CASE(substractionAssign)
{
	gvec2f v1(3, 4);
	gvec2f v2(1, 2);
	v1 -= v2;
	HTEST_ASSERT(v1.x == 2 && v1.y == 2, "");
}

HTEST_CASE(multiplicationVectorAssign)
{
	gvec2f v1(1, 2);
	gvec2f v2(2, 4);
	v1 *= v2;
	HTEST_ASSERT(v1.x == 2 && v1.y == 8, "");
}

HTEST_CASE(divisionVectorAssign)
{
	gvec2f v1(4, 6);
	gvec2f v2(2, 3);
	v1 /= v2;
	HTEST_ASSERT(v1.x == 2 && v1.y == 2, "");
}

HTEST_CASE(multiplicationAssign)
{
	gvec2f v(1, 2);
	v *= 2;
	HTEST_ASSERT(v.x == 2 && v.y == 4, "");
}

HTEST_CASE(divisionAssign)
{
	gvec2f v(4, 8);
	v /= 2;
	HTEST_ASSERT(v.x == 2 && v.y == 4, "");
}

HTEST_CASE(equal)
{
	gvec2f v1(4, 6);
	gvec2f v2(4, 6);
	HTEST_ASSERT(v1 == v2, "");
}

HTEST_CASE(notEqual)
{
	gvec2f v1(4, 6);
	gvec2f v2(2, 3);
	HTEST_ASSERT(v1 != v2, "");
}

HTEST_CASE(angleValues)
{
	HTEST_ASSERT(heqf(gvec2f(0.0f, -1.0f).angle(), 90.0f) && heqf(gvec2f(0.0f, 1.0f).angle(), -90.0f) && heqf(gvec2f(1.0f, -1.0f).angle(), 45.0f),
		"angle() is atan2(-y, x) in degrees: 90 for (0, -1), -90 for (0, 1), 45 for (1, -1)");
	HTEST_ASSERT(heqf(gvec2f(-1.0f, 0.0f).angle(), -180.0f) && heqf(gvec2i(-1, 0).angle(), 180.0f), "angle() of (-1, 0) is -180 for float (y is negated to -0.0f) and 180 for int");
	float nullAngle = gvec2f(0.0f, 0.0f).angle();
	HTEST_ASSERT(nullAngle == 0.0f && signbit(nullAngle), "angle() of the null vector is -0");
}

HTEST_CASE(rotateAngle)
{
	HTEST_ASSERT(heqf(gvec2f(1.0f, 0.0f).rotated(30.0f).angle(), -30.0f), "rotate(a) changes angle() by -a");
}

HTEST_CASE(crossFormula)
{
	HTEST_ASSERT(gvec2f(1.0f, 0.0f).cross(gvec2f(0.0f, 1.0f)) == 1.0f && gvec2f(2.0f, 3.0f).cross(gvec2f(5.0f, 7.0f)) == -1.0f, "cross() is x1 * y2 - y1 * x2: +1 for (1, 0) x (0, 1)");
}

HTEST_CASE(lengthRange)
{
	HTEST_ASSERT(gvec2d(1e-30, 0.0).length() == 0.0f && isinf(gvec2d(1e20, 0.0).length()), "length() of a double vector has float range: 0 for (1e-30, 0), inf for (1e20, 0)");
}

HTEST_CASE(normalizeTypes)
{
	gvec2d null(0.0, 0.0);
	null.normalize();
	HTEST_ASSERT(null == gvec2d(0.0, 0.0), "normalize() leaves the null vector as it is");
	HTEST_ASSERT(gvec2d(1e-30, 0.0).normalized() == gvec2d(1e-30, 0.0) && gvec2d(1e20, 0.0).normalized() == gvec2d(0.0, 0.0),
		"normalized() of a double vector: unchanged when the float length is 0, null when it is inf");
	HTEST_ASSERT(gvec2i(3, 4).normalized() == gvec2i(0, 0) && gvec2i(5, 0).normalized() == gvec2i(1, 0), "normalized() of an int vector truncates");
}

HTEST_CASE(mixedTypes)
{
	HTEST_ASSERT(gvec2i(1, 1) + gvec2f(0.6f, 0.6f) == gvec2i(1, 1) && gvec2f(0.6f, 0.6f) + gvec2i(1, 1) == gvec2f(1.6f, 1.6f),
		"the result of a mixed operation takes the left operand's type and is truncated to it");
	gvec2i truncated = gvec2f(1.9f, -1.9f);
	HTEST_ASSERT(truncated == gvec2i(1, -1), "the converting constructor truncates silently");
}

HTEST_CASE(intScalars)
{
	HTEST_ASSERT(gvec2i(7, 7) / 2 == gvec2i(3, 3) && gvec2i(-7, -7) / 2 == gvec2i(-3, -3), "an int vector divided by an int truncates toward zero");
	HTEST_ASSERT(gvec2i(1, 1) * 0.5f == gvec2i(0, 0), "an int vector multiplied by a float is truncated");
	HTEST_ASSERT(gvec2i(41, 41) / 41.0f == gvec2i(0, 0) && gvec2i(49, 49) / 49.0 == gvec2i(0, 0), "an int vector divided by a floating-point value is multiplied by the rounded reciprocal and can be off by one");
}

HTEST_CASE(floatDivisors)
{
	gvec2f byZero = gvec2f(1.0f, 1.0f) / 0.0f;
	HTEST_ASSERT(isinf(byZero.x) && isinf(byZero.y), "(1, 1) / 0.0f is (inf, inf)");
	gvec2f zeroByZero = gvec2f(0.0f, 0.0f) / 0.0f;
	HTEST_ASSERT(isnan(zeroByZero.x) && isnan(zeroByZero.y), "(0, 0) / 0.0f is NaN");
}

HTEST_CASE(rotateInt)
{
	HTEST_ASSERT(gvec2i(10, 0).rotated(60.0f) == gvec2i(5, 8) && gvec2i(10, 0).rotated(120.0f) == gvec2i(-4, 8), "rotate() of an int vector truncates: (10, 0) rotated by 60 is (5, 8), by 120 (-4, 8)");
}

HTEST_CASE(defaultValues)
{
	gvec2f v;
	HTEST_ASSERT(v.x == 0.0f && v.y == 0.0f, "a default-constructed vector is null");
}

HTEST_CASE(compoundCopy)
{
	gvec2f a(1.0f, 1.0f);
	gvec2f b(1.0f, 2.0f);
	(a += b) += b;
	HTEST_ASSERT(a == gvec2f(2.0f, 3.0f), "the compound operators return a copy: (a += b) += b adds b to a once");
}

HTEST_CASE(typeProperties)
{
	HTEST_ASSERT(sizeof(gvec2f) == 8 && std::is_standard_layout<gvec2f>::value && std::is_trivially_copyable<gvec2f>::value, "gvec2f is 8 bytes, standard layout and trivially copyable");
}

HTEST_SUITE_END
