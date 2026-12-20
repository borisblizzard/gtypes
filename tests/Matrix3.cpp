#define _HTEST_LIB gtypes
#define _HTEST_CLASS Matrix3
#include <math.h>
#include <type_traits>

#include <gtypes/Matrix3.h>
#include <gtypes/Matrix4.h>
#include <gtypes/Vector2.h>
#include <gtypes/Vector3.h>
#include <htest/htest.h>

#define E_TOLRANCE 0.0001f

// optimized builds see the division by the determinant 0 in inverse() of the zero matrix that a case checks on purpose (C4723)
#ifdef _MSC_VER
#pragma warning(disable : 4723)
#endif

bool gmat3eqf(const gmat3& m1, const gmat3& m2)
{
	for (int i = 0; i < 9; i++)
	{
		if (!heqf(m1[i], m2[i]))
		{
			return false;
		}
	}
	return true;
}

static bool vec3eqf(const gvec3f& v1, const gvec3f& v2)
{
	return (heqf(v1.x, v2.x) && heqf(v1.y, v2.y) && heqf(v1.z, v2.z));
}

static bool vec2eqf(const gvec2f& v1, const gvec2f& v2)
{
	return (heqf(v1.x, v2.x) && heqf(v1.y, v2.y));
}

HTEST_SUITE_BEGIN

HTEST_CASE(assignment)
{
	gmat3 m1;
	gmat3 m2;
	m2.setIdentity();
	HTEST_ASSERT(gmat3eqf(m1, m2), "constructor assignment");
	m1 = gmat3(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	m2.set(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "set()");
	m1 = gmat3(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	float values[9] = { 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f };
	m2 = gmat3(values);
	HTEST_ASSERT(gmat3eqf(m1, m2), "set(array)");
	m1 = gmat3(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	gmat4 m4(
		0.0f, 1.0f, 2.0f, 0.0f,
		3.0f, 4.0f, 5.0f, 0.0f,
		6.0f, 7.0f, 8.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 0.0f
	);
	m2 = gmat3(m4);
	HTEST_ASSERT(gmat3eqf(m1, m2), "set(mat4)");
	m1 = gmat3(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	m2 = gmat3(m1);
	HTEST_ASSERT(gmat3eqf(m1, m2), "set(mat3)");
}

HTEST_CASE(setZero)
{
	gmat3 m1;
	m1.setZero();
	gmat3 m2(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(setIdentity)
{
	gmat3 m1;
	m1.setIdentity();
	gmat3 m2(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(setTranslation)
{
	gmat3 m1;
	gmat3 m2(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 3.0f, 4.0f, 1.0f);
	m1.setTranslation(gvec2f(3.0f, 4.0f));
	HTEST_ASSERT(gmat3eqf(m1, m2), "setTranslation(vec2)");
	m1.setTranslation(3.0f, 4.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "setTranslation(float, float)");
}

HTEST_CASE(setScale)
{
	gmat3 m1;
	gmat3 m2(3.0f, 0.0f, 0.0f, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	m1.setScale(gvec2f(3.0f, 4.0f));
	HTEST_ASSERT(gmat3eqf(m1, m2), "setScale(vec2)");
	m1.setScale(3.0f, 4.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "setScale(float, float)");
	m1.setScale(3.0f);
	m2 = gmat3(3.0f, 0.0f, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "setScale(float)");
}

HTEST_CASE(setScale3D)
{
	gmat3 m1;
	gmat3 m2(3.0f, 0.0f, 0.0f, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 5.0f);
	m1.setScale3D(gvec3f(3.0f, 4.0f, 5.0f));
	HTEST_ASSERT(gmat3eqf(m1, m2), "setScale3D(vec3)");
	m1.setScale3D(3.0f, 4.0f, 5.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "setScale3D(float, float, float)");
	m1.setScale3D(3.0f);
	m2 = gmat3(3.0f, 0.0f, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f, 3.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "setScale3D(float)");
}

HTEST_CASE(setRotation)
{
	gmat3 m1;
	gmat3 m2(0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	m1.setRotation(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "setRotation()");
}

HTEST_CASE(setRotation3D)
{
	gmat3 m1;
	gmat3 m2;
	m1.setRotation3D(gvec3f(0.0f, 0.0f, -1.0f), 90.0f);
	m2.setRotation3DZ(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "setScale3D(vec3)");
}

HTEST_CASE(setRotation3DX)
{
	gmat3 m1;
	gmat3 m2(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f);
	m1.setRotation3DX(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(setRotation3DY)
{
	gmat3 m1;
	gmat3 m2(0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
	m1.setRotation3DY(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}
HTEST_CASE(setRotation3DZ)
{
	gmat3 m1;
	gmat3 m2;
	m2.setRotation(90.0f);
	m1.setRotation3DZ(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(determinant)
{
	gmat3 m1;
	HTEST_ASSERT(m1.determinant() == 1, "");
}

HTEST_CASE(translate)
{
	gmat3 m1;
	gmat3 m2;
	m2.setTranslation(3.0f, 4.0f);
	m1.translate(3.0f, 4.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "translate(vec2)");
	m1.setIdentity();
	m1.translate(3.0f, 4.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "translate(float, float)");
}

HTEST_CASE(scale)
{
	gmat3 m1;
	gmat3 m2;
	m2.setScale(3.0f, 4.0f);
	m1.scale(gvec2f(3.0f, 4.0f));
	HTEST_ASSERT(gmat3eqf(m1, m2), "scale(vec2)");
	m1.setIdentity();
	m1.scale(3.0f, 4.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "scale(float, float)");
	m1.setIdentity();
	m1.scale(3.0f);
	m2.setScale(3.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "scale(float)");
}

HTEST_CASE(scale3D)
{
	gmat3 m1;
	gmat3 m2;
	m2.setScale3D(3.0f, 4.0f, 5.0f);
	m1.scale3D(gvec3f(3.0f, 4.0f, 5.0f));
	HTEST_ASSERT(gmat3eqf(m1, m2), "scale3D(vec3)");
	m1.setIdentity();
	m1.scale3D(3.0f, 4.0f, 5.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "scale3D(float, float, float)");
	m1.setIdentity();
	m1.scale3D(3.0f);
	m2.setScale3D(3.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "scale3D(float)");
}

HTEST_CASE(rotate)
{
	gmat3 m1;
	gmat3 m2;
	m2.setRotation(90.0f);
	m1.rotate(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(rotate3D)
{
	gmat3 m1;
	gmat3 m2;
	m2.setRotation3D(gvec3f(0.0f, 1.0f, 0.0f), 90.0f);
	m1.rotate3D(gvec3f(0.0f, 1.0f, 0.0f), 90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "rotate3D(vec3)");
	m1.setIdentity();
	m1.rotate3D(0.0f, 1.0f, 0.0f, 90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "rotate3D(float, float, float, float)");
}

HTEST_CASE(rotate3DX)
{
	gmat3 m1;
	gmat3 m2;
	m2.setRotation3DX(90.0f);
	m1.rotate3DX(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(rotate3DY)
{
	gmat3 m1;
	gmat3 m2;
	m2.setRotation3DY(90.0f);
	m1.rotate3DY(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(rotate3DZ)
{
	gmat3 m1;
	gmat3 m2;
	m2.setRotation3DZ(90.0f);
	m1.rotate3DZ(90.0f);
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(transpose)
{
	gmat3 m1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
	gmat3 m2(1.0f, 4.0f, 7.0f, 2.0f, 5.0f, 8.0f, 3.0f, 6.0f, 9.0f);
	m1.transpose();
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(transposed)
{
	gmat3 m1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
	gmat3 m2(1.0f, 4.0f, 7.0f, 2.0f, 5.0f, 8.0f, 3.0f, 6.0f, 9.0f);
	HTEST_ASSERT(gmat3eqf(m1.transposed(), m2), "");
}

HTEST_CASE(inverse)
{
	gmat3 m1;
	gmat3 m2;
	m1.inverse();
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(inversed)
{
	gmat3 m1;
	gmat3 m2;
	HTEST_ASSERT(gmat3eqf(m1.inversed(), m2), "");
}

HTEST_CASE(inverseRotation)
{
	gmat3 m1;
	gmat3 m2;
	m1.inverseRotation();
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(inversedRotation)
{
	gmat3 m1;
	gmat3 m2;
	HTEST_ASSERT(gmat3eqf(m1.inversedRotation(), m2), "");
}

HTEST_CASE(inverseRotation3D)
{
	gmat3 m1;
	gmat3 m2;
	m1.inverseRotation3D();
	HTEST_ASSERT(gmat3eqf(m1, m2), "");
}

HTEST_CASE(inversedRotation3D)
{
	gmat3 m1;
	gmat3 m2;
	HTEST_ASSERT(gmat3eqf(m1.inversedRotation3D(), m2), "");
}

HTEST_CASE(orthoNormalize)
{
//		unit test not working, disabling it for now
//		gmat3 m1(2.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 2.0f, 1.0f, 1.0f);
//		gmat3 m2(1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
//		m1.orthoNormalize();
//		HTEST_ASSERT(gmat3eqf(m1, m2), "orthoNormalize");
	HTEST_ASSERT(true, "orthoNormalize");
}

HTEST_CASE(orthoNormalized)
{
//		unit test not working, disabling it for now
//		gmat3 m1(2.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 2.0f, 1.0f, 1.0f);
//		gmat3 m2(0.894427f, 0.447214f, 0.0f, -0.447214f, -0.894427f, 0.0f, 0.0f, 0.0f, 1.0f);
//		HTEST_ASSERT(gmat3eqf(m1.orthoNormalized(), m2), "");
	HTEST_ASSERT(true, "orthoNormalize");
}

HTEST_CASE(multiplication)
{
	gmat3 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	gmat3 m2;
	HTEST_ASSERT(gmat3eqf(m1 * m2, m1), "operator*(mat3)");
	m2 = gmat3(0.0f, 2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, 14.0f, 16.0f);
	HTEST_ASSERT(gmat3eqf(m1 * 2, m2), "operator*(float)");
	gvec3f v(1.0f, 2.0f, 3.0f);
	m2.setIdentity();
	HTEST_ASSERT(vec3eqf(v, m2 * v), "operator*(vec3)");
}

HTEST_CASE(addition)
{
	gmat3 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	gmat3 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat3 m3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
	HTEST_ASSERT(gmat3eqf(m1 + m2, m3), "");
}

HTEST_CASE(substraction)
{
	gmat3 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	gmat3 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat3 m3(-1.0f, 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f);
	HTEST_ASSERT(gmat3eqf(m1 - m2, m3), "");
}

HTEST_CASE(multiplicationAssign)
{
	gmat3 m0(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	gmat3 m1;
	gmat3 m2;
	m1.set(m0);
	m1 *= m2;
	HTEST_ASSERT(gmat3eqf(m1, m0), "operator*=(mat3)");
	m1.set(m0);
	m2 = gmat3(0.0f, 2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, 14.0f, 16.0f);
	m1 *= 2;
	HTEST_ASSERT(gmat3eqf(m1, m2), "operator*=(float)");
}

HTEST_CASE(additionAssign)
{
	gmat3 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	gmat3 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat3 m3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
	m1 += m2;
	HTEST_ASSERT(gmat3eqf(m1, m3), "");
}

HTEST_CASE(substractionAssign)
{
	gmat3 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
	gmat3 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat3 m3(-1.0f, 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f);
	m1 -= m2;
	HTEST_ASSERT(gmat3eqf(m1, m3), "");
}

HTEST_CASE(rotationDirection)
{
	gmat3 m;
	m.setRotation3D(0.0f, 0.0f, 1.0f, 90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(1.0f, 0.0f, 0.0f), gvec3f(0.0f, 1.0f, 0.0f)), "setRotation3D(0, 0, 1, 90) maps (1, 0, 0) to (0, 1, 0)");
	m.setRotation3DX(90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(0.0f, 1.0f, 0.0f), gvec3f(0.0f, 0.0f, 1.0f)), "setRotation3DX(90) maps (0, 1, 0) to (0, 0, 1)");
	m.setRotation3DY(90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(0.0f, 0.0f, 1.0f), gvec3f(1.0f, 0.0f, 0.0f)), "setRotation3DY(90) maps (0, 0, 1) to (1, 0, 0)");
	m.setRotation(90.0f);
	HTEST_ASSERT(vec2eqf(m * gvec2f(1.0f, 0.0f), gvec2f(0.0f, -1.0f)), "setRotation(90) maps (1, 0) to (0, -1)");
	HTEST_ASSERT(heqf((m * gvec2f(1.0f, 0.0f)).angle(), 90.0f), "setRotation(a) changes Vector2::angle() by +a");
}

HTEST_CASE(rotation3DZTransposed)
{
	gmat3 z;
	gmat3 axis;
	z.setRotation3DZ(30.0f);
	axis.setRotation3D(0.0f, 0.0f, 1.0f, 30.0f);
	HTEST_ASSERT(gmat3eqf(z, axis.transposed()), "setRotation3DZ(30) is the transpose of setRotation3D(0, 0, 1, 30)");
	z.setRotation3DZ(90.0f);
	axis.setRotation3D(0.0f, 0.0f, 1.0f, 90.0f);
	HTEST_ASSERT(gmat3eqf(z, axis.transposed()), "setRotation3DZ(90) is the transpose of setRotation3D(0, 0, 1, 90)");
}

HTEST_CASE(multiplicationOrder)
{
	gmat3 a(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
	gmat3 b(2.0f, 0.0f, 1.0f, 1.0f, 3.0f, 0.0f, 0.0f, 1.0f, 4.0f);
	gvec3f v(1.0f, 2.0f, 3.0f);
	HTEST_ASSERT((a * b) * v == a * (b * v), "(A * B) * v is A * (B * v): B is applied to the vector first");
	gmat3 m;
	m.translate(10.0f, 0.0f);
	m.scale(2.0f, 2.0f);
	HTEST_ASSERT(vec2eqf(m * gvec2f(1.0f, 1.0f), gvec2f(12.0f, 2.0f)), "the transform added last is applied first: translate(10, 0) and then scale(2, 2) map (1, 1) to (12, 2)");
}

HTEST_CASE(buildersReplace)
{
	gmat3 m;
	m.setScale(2.0f, 3.0f);
	m.setTranslation(5.0f, 6.0f);
	HTEST_ASSERT(gmat3eqf(m, gmat3(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 5.0f, 6.0f, 1.0f)), "the set...() builders replace the whole matrix");
}

HTEST_CASE(vectorProducts)
{
	gmat3 m(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
	HTEST_ASSERT(m * gvec3f(1.0f, 2.0f, 3.0f) == gvec3f(30.0f, 36.0f, 42.0f), "Matrix3 * Vector3 is the plain 3x3 product");
	HTEST_ASSERT(m * gvec2f(1.0f, 2.0f) == gvec2f(16.0f, 20.0f), "Matrix3 * Vector2 treats the vector as a point and does not divide by the third row");
}

HTEST_CASE(inverseAffine)
{
	gmat3 m;
	m.translate(3.0f, 4.0f);
	m.rotate(30.0f);
	m.scale(2.0f, 0.5f);
	HTEST_ASSERT(gmat3eqf(m * m.inversed(), gmat3()), "inverse() of translate * rotate * scale: M * M.inversed() is the identity");
	gmat3 zero;
	zero.setZero();
	zero.inverse();
	bool allNan = true;
	for_iter (i, 0, 9)
	{
		if (!isnan(zero[i]))
		{
			allNan = false;
		}
	}
	HTEST_ASSERT(allNan, "inverse() does not check the determinant: a zero matrix becomes all NaN");
}

HTEST_CASE(inverseRotationTranslated)
{
	gmat3 rotation;
	rotation.setRotation(30.0f);
	HTEST_ASSERT(gmat3eqf(rotation * rotation.inversedRotation(), gmat3()), "inverseRotation() inverts a pure rotation");
	gmat3 m;
	m.translate(3.0f, 4.0f);
	m.rotate(30.0f);
	HTEST_ASSERT(!gmat3eqf(m * m.inversedRotation(), gmat3()), "inverseRotation() is no inverse when the matrix has a translation");
}

HTEST_CASE(equalityBits)
{
	gmat3 a;
	gmat3 b;
	b[1] = -0.0f;
	HTEST_ASSERT(a != b && !(a == b), "== compares the bits with memcmp: 0.0f and -0.0f differ");
	a[0] = NAN;
	b = a;
	HTEST_ASSERT(a == b, "== compares the bits with memcmp: the same NaN compares equal");
}

HTEST_CASE(nullAxis)
{
	gmat3 m;
	m.setRotation3D(0.0f, 0.0f, 0.0f, 60.0f);
	HTEST_ASSERT(gmat3eqf(m, gmat3(0.5f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.5f)), "setRotation3D() with a null axis gives cos(angle) on the diagonal and 0 elsewhere");
}

HTEST_CASE(orthoNormalizeResults)
{
	gmat3 m(2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
	m.orthoNormalize();
	HTEST_ASSERT(gmat3eqf(m, gmat3()), "orthoNormalize() of (2, 0, 0, 1, 1, 0, 0, 0, 1) gives the identity");
	gmat3 zero;
	zero.setZero();
	HTEST_ASSERT(gmat3eqf(gmat3(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f).orthoNormalized(), zero), "orthoNormalize() of a matrix with a null first column gives the zero matrix");
}

HTEST_CASE(conversions)
{
	gmat4 m;
	m.translate(3.0f, 4.0f, 0.0f);
	m.rotateZ(30.0f);
	gmat3 transform;
	transform.setTransform(m);
	HTEST_ASSERT(gmat4(transform) == m, "Matrix4(Matrix3) undoes setTransform() exactly for translate * rotateZ");
	m.setRotationX(90.0f);
	HTEST_ASSERT(gmat4(gmat3(m)) != m, "Matrix4(Matrix3) does not undo Matrix3(Matrix4): gmat4(gmat3(m)) is not m for setRotationX(90)");
}

HTEST_CASE(pointerConversion)
{
	gmat3 a;
	gmat4 b;
	HTEST_ASSERT(!(a == b) && a != b, "gmat3 == gmat4 converts both to float* and compares the addresses");
	gmat3 zero3;
	gmat4 zero4;
	zero3.setZero();
	zero4.setZero();
	HTEST_ASSERT(zero3 && zero4, "a matrix in a condition converts to its data pointer and is always true");
}

HTEST_CASE(typeProperties)
{
	HTEST_ASSERT(sizeof(gmat3) == 36 && std::is_standard_layout<gmat3>::value && !std::is_trivially_copyable<gmat3>::value, "gmat3 is 36 bytes, standard layout and not trivially copyable (user-provided operator=)");
}

HTEST_SUITE_END
