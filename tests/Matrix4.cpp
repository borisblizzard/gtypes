#define _HTEST_LIB gtypes
#define _HTEST_CLASS Matrix4
#include <math.h>
#include <type_traits>

#include <gtypes/Matrix3.h>
#include <gtypes/Matrix4.h>
#include <gtypes/Vector2.h>
#include <gtypes/Vector3.h>
#include <htest/htest.h>

#define E_TOLRANCE 0.0001f

// optimized builds see the division by the width 0 in setOrthoProjection() that a case checks on purpose (C4723)
#ifdef _MSC_VER
#pragma warning(disable : 4723)
#endif

bool gmat4eqf(const gmat4& m1, const gmat4& m2)
{
	for (int i = 0; i < 16; i++)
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

static bool isNullRow(const gmat4& m, int row)
{
	return (m[row] == 0.0f && m[row + 4] == 0.0f && m[row + 8] == 0.0f);
}

HTEST_SUITE_BEGIN

HTEST_CASE(assignment)
{
	gmat4 m1;
	gmat4 m2;
	m2.setIdentity();
	HTEST_ASSERT(gmat4eqf(m1, m2), "constructor assignment");
	m1 = gmat4(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 0.0f);
	m2.set(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 0.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "set()");
	m1 = gmat4(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 0.0f);
	float values[16] = { 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 0.0f };
	m2 = gmat4(values);
	HTEST_ASSERT(gmat4eqf(m1, m2), "set(array)");
	m1 = gmat4(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f,
		10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f);
	m2 = gmat4(m1);
	HTEST_ASSERT(gmat4eqf(m1, m2), "set(mat4)");
}

HTEST_CASE(setZero)
{
	gmat4 m1;
	m1.setZero();
	gmat4 m2(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "");
}

HTEST_CASE(setIdentity)
{
	gmat4 m1;
	m1.setIdentity();
	gmat4 m2(1.0f, 0.0f, 0.0f, 0.0f,
			 0.0f, 1.0f, 0.0f, 0.0f,
			 0.0f, 0.0f, 1.0f, 0.0f,
			 0.0f, 0.0f, 0.0f, 1.0f
			 );
	HTEST_ASSERT(gmat4eqf(m1, m2), "");
}

HTEST_CASE(setTranslation)
{
	gmat4 m1;
	m1.setIdentity();
	gmat4 m2(1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		3.0f, 4.0f, 1.0f, 1.0f
		);
	m1.setTranslation(gvec3f(3.0f, 4.0f, 1.0f));
	HTEST_ASSERT(gmat4eqf(m1, m2), "setTranslation(vec2)");
	m1.setTranslation(3.0f, 4.0f, 1.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "setTranslation(float, float)");
}

HTEST_CASE(setScale)
{
	gmat4 m1;
	gmat4 m2(3.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 4.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
		);
	m1.setScale(gvec3f(3.0f, 4.0f, 1.0f));
	HTEST_ASSERT(gmat4eqf(m1, m2), "setScale(vec3)");
	m1.setScale(3.0f, 4.0f, 1.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "setScale(float, float, float)");
	m1.setScale(3.0f);
	m2 = gmat4(3.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 3.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 3.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
		);
	HTEST_ASSERT(gmat4eqf(m1, m2), "setScale(float)");
}

HTEST_CASE(setRotation)
{
	HTEST_ASSERT(true, "setRotation()"); //todo
}

HTEST_CASE(det)
{
	gmat4 m1;
	HTEST_ASSERT(m1.determinant() == 1, "");
}

HTEST_CASE(transpose)
{
	gmat4 m1(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
	gmat4 m2(1.0f, 5.0f, 9.0f, 13.0f, 2.0f, 6.0f, 10.0f, 14.0f, 3.0f, 7.0f, 11.0f, 15.0f, 4.0f, 8.0f, 12.0f, 16.0f);
	m1.transpose();
	HTEST_ASSERT(gmat4eqf(m1, m2), "");
}

HTEST_CASE(translate)
{
	gmat4 m1;
	gmat4 m2;
	m2.setTranslation(3.0f, 4.0f, 1.0f);
	m1.translate(3.0f, 4.0f, 1.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "translate(vec3)");
	m1.setIdentity();
	m1.translate(3.0f, 4.0f, 1.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "translate(float, float, float)");
}

HTEST_CASE(scale)
{
	gmat4 m1;
	gmat4 m2;
	m2.setScale(3.0f, 4.0f, 1.0f);
	m1.scale(gvec3f(3.0f, 4.0f, 1.0f));
	HTEST_ASSERT(gmat4eqf(m1, m2), "scale(vec3)");
	m1.setIdentity();
	m1.scale(3.0f, 4.0f, 1.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "scale(float, float, float)");
	m1.setIdentity();
	m1.scale(3.0f);
	m2.setScale(3.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "scale(float)");
}

HTEST_CASE(rotate)
{
	gmat4 m1;
	gmat4 m2;
	m2.setRotation(gvec3f(0.0f, 1.0f, 0.0f), 90.0f);
	m1.rotate(gvec3f(0.0f, 1.0f, 0.0f), 90.0f);
	HTEST_ASSERT(gmat4eqf(m1, m2), "");
}

HTEST_CASE(inverse)
{
	gmat4 m1;
	gmat4 m2;
	m1.inverse();
	HTEST_ASSERT(gmat4eqf(m1, m2), "");
}

HTEST_CASE(inversed)
{
	gmat4 m1;
	gmat4 m2;
	HTEST_ASSERT(gmat4eqf(m1.inversed(), m2), "");
}

HTEST_CASE(inverseRotation)
{
	gmat4 m1;
	gmat4 m2;
	m1.inverseRotation();
	HTEST_ASSERT(gmat4eqf(m1, m2), "");
}

HTEST_CASE(inversedRotation)
{
	gmat4 m1;
	gmat4 m2;
	HTEST_ASSERT(gmat4eqf(m1.inversedRotation(), m2), "");
}

HTEST_CASE(multiplication)
{
	gmat4 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f);
	gmat4 m2;
	HTEST_ASSERT(gmat4eqf(m1 * m2, m1), "operator*(mat4)");
	m2 = gmat4(0.0f, 2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, 14.0f, 16.0f, 18.0f, 20.0f, 22.0f, 24.0f, 26.0f, 28.0f, 30.0f);
	HTEST_ASSERT(gmat4eqf(m1 * 2, m2), "operator*(float)");
	gvec3f v(1.0f, 2.0f, 3.0f);
	m2.setIdentity();
	HTEST_ASSERT(vec3eqf(v, m2 * v), "operator*(vec3)");
}

HTEST_CASE(addition)
{
	gmat4 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f);
	gmat4 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat4 m3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
	HTEST_ASSERT(gmat4eqf(m1 + m2, m3), "");
}

HTEST_CASE(substraction)
{
	gmat4 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f);
	gmat4 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat4 m3(-1.0f, 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f);
	HTEST_ASSERT(gmat4eqf(m1 - m2, m3), "");
}

HTEST_CASE(multiplicationAssign)
{
	gmat4 m0(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f);
	gmat4 m1;
	gmat4 m2;
	m1.set(m0);
	m1 *= m2;
	HTEST_ASSERT(gmat4eqf(m1, m0), "operator*=(mat4)");
	m1.set(m0);
	m2 = gmat4(0.0f, 2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, 14.0f, 16.0f, 18.0f, 20.0f, 22.0f, 24.0f, 26.0f, 28.0f, 30.0f);
	m1 *= 2;
	HTEST_ASSERT(gmat4eqf(m1, m2), "operator*=(float)");
}

HTEST_CASE(additionAssign)
{
	gmat4 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f);
	gmat4 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat4 m3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
	m1 += m2;
	HTEST_ASSERT(gmat4eqf(m1, m3), "");
}

HTEST_CASE(substractionAssign)
{
	gmat4 m1(0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f);
	gmat4 m2(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	gmat4 m3(-1.0f, 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f);
	m1 -= m2;
	HTEST_ASSERT(gmat4eqf(m1, m3), "");
}

HTEST_CASE(rotationDirection)
{
	gmat4 m;
	m.setRotationZ(90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(1.0f, 0.0f, 0.0f), gvec3f(0.0f, 1.0f, 0.0f)), "setRotationZ(90) maps (1, 0, 0) to (0, 1, 0)");
	m.setRotation(0.0f, 0.0f, 1.0f, 90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(1.0f, 0.0f, 0.0f), gvec3f(0.0f, 1.0f, 0.0f)), "setRotation(0, 0, 1, 90) maps (1, 0, 0) to (0, 1, 0)");
	m.setRotationX(90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(0.0f, 1.0f, 0.0f), gvec3f(0.0f, 0.0f, 1.0f)), "setRotationX(90) maps (0, 1, 0) to (0, 0, 1)");
	m.setRotationY(90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(0.0f, 0.0f, 1.0f), gvec3f(1.0f, 0.0f, 0.0f)), "setRotationY(90) maps (0, 0, 1) to (1, 0, 0)");
}

HTEST_CASE(multiplicationOrder)
{
	gmat4 a(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
	gmat4 b(2.0f, 0.0f, 1.0f, 0.0f, 1.0f, 3.0f, 0.0f, 1.0f, 0.0f, 1.0f, 4.0f, 0.0f, 1.0f, 0.0f, 0.0f, 2.0f);
	gvec4f v(1.0f, 2.0f, 3.0f, 4.0f);
	HTEST_ASSERT((a * b) * v == a * (b * v), "(A * B) * v is A * (B * v): B is applied to the vector first");
	gmat4 m;
	m.translate(10.0f, 0.0f, 0.0f);
	m.rotateZ(90.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(1.0f, 0.0f, 0.0f), gvec3f(10.0f, 1.0f, 0.0f)), "translate(10, 0, 0) and then rotateZ(90) map (1, 0, 0) to (10, 1, 0): rotated, then translated");
	m.setIdentity();
	m.rotateZ(90.0f);
	m.translate(10.0f, 0.0f, 0.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(1.0f, 0.0f, 0.0f), gvec3f(0.0f, 11.0f, 0.0f)), "rotateZ(90) and then translate(10, 0, 0) map (1, 0, 0) to (0, 11, 0): translated, then rotated");
}

HTEST_CASE(buildersReplace)
{
	gmat4 m;
	m.setRotationX(30.0f);
	m.setScale(2.0f, 3.0f, 4.0f);
	HTEST_ASSERT(gmat4eqf(m, gmat4(2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f)), "the set...() builders replace the whole matrix");
}

HTEST_CASE(vectorProducts)
{
	gmat4 m(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
	HTEST_ASSERT(m * gvec4f(1.0f, 2.0f, 3.0f, 4.0f) == gvec4f(90.0f, 100.0f, 110.0f, 120.0f), "Matrix4 * Vector4 uses all sixteen values");
	gmat4 translation;
	translation.setTranslation(3.0f, 4.0f, 5.0f);
	translation[15] = 2.0f;
	HTEST_ASSERT(translation * gvec3f(1.0f, 2.0f, 3.0f) == gvec3f(4.0f, 6.0f, 8.0f), "Matrix4 * Vector3 treats the vector as a point and does not divide by w");
	HTEST_ASSERT(translation * gvec2f(1.0f, 2.0f) == gvec2f(4.0f, 6.0f), "Matrix4 * Vector2 treats the vector as a point and does not divide by w");
}

HTEST_CASE(lookAtResults)
{
	gvec3f eye(3.0f, 4.0f, 5.0f);
	gvec3f target(1.0f, 1.0f, 1.0f);
	gvec3f up(0.0f, 1.0f, 0.0f);
	gmat4 m;
	m.lookAt(eye, target, up);
	gvec3f z = (eye - target).normalized();
	gvec3f x = up.cross(z).normalized();
	HTEST_ASSERT(vec3eqf(gvec3f(m[2], m[6], m[10]), z) && vec3eqf(gvec3f(m[0], m[4], m[8]), x) && vec3eqf(gvec3f(m[1], m[5], m[9]), z.cross(x)),
		"lookAt(): the rows are view x = normalized(up cross z), view y = z cross x and view z = normalized(eye - target)");
	HTEST_ASSERT(vec3eqf(m * eye, gvec3f(0.0f, 0.0f, 0.0f)) && vec3eqf(m * target, gvec3f(0.0f, 0.0f, -(eye - target).length())), "lookAt(): M * eye is (0, 0, 0) and M * target is (0, 0, -distance)");
	gmat4 translated;
	translated.translate(5.0f, 6.0f, 7.0f);
	translated.lookAt(eye, target, up);
	HTEST_ASSERT(translated == m, "lookAt() overwrites the matrix: a previous translate() has no effect");
	m.lookAt(eye, eye, up);
	HTEST_ASSERT(isNullRow(m, 0) && isNullRow(m, 1) && isNullRow(m, 2), "lookAt() with eye == target gives null rows");
	m.lookAt(gvec3f(0.0f, 5.0f, 0.0f), gvec3f(0.0f, 0.0f, 0.0f), up);
	HTEST_ASSERT(isNullRow(m, 0) && isNullRow(m, 1), "lookAt() with up parallel to the view direction gives null rows");
}

HTEST_CASE(projections)
{
	gmat4 m;
	m.setPerspective(90.0f, 2.0f, 1.0f, 10.0f);
	HTEST_ASSERT(heqf(m[0], 2.0f) && heqf(m[5], 1.0f) && m[11] == -1.0f, "setPerspective(90, 2, 1, 10): data[0] is cot(fov / 2) * aspect = 2, data[5] is cot(fov / 2) = 1, data[11] is -1");
	gvec4f nearPoint = m * gvec4f(0.0f, 0.0f, -1.0f, 1.0f);
	gvec4f farPoint = m * gvec4f(0.0f, 0.0f, -10.0f, 1.0f);
	HTEST_ASSERT(heqf(nearPoint.z / nearPoint.w, -1.0f) && heqf(farPoint.z / farPoint.w, 1.0f), "setPerspective(): after dividing by w, z = -nearZ maps to -1 and z = -farZ to +1");
	m.setOrthoProjection(grectf(10.0f, 20.0f, 100.0f, 50.0f));
	HTEST_ASSERT(vec3eqf(m * gvec3f(-10.0f, -20.0f, 0.0f), gvec3f(-1.0f, 1.0f, 0.0f)) && vec3eqf(m * gvec3f(90.0f, 30.0f, 0.0f), gvec3f(1.0f, -1.0f, 0.0f)) &&
		vec3eqf(m * gvec3f(10.0f, 20.0f, 0.0f), gvec3f(-0.6f, -0.6f, 0.0f)), "setOrthoProjection(rect) adds rect.x / rect.y: (-10, -20) maps to (-1, 1), (90, 30) to (1, -1), (10, 20) to (-0.6, -0.6)");
	HTEST_ASSERT(heqf((m * gvec3f(0.0f, 0.0f, 0.5f)).z, -1.0f) && heqf((m * gvec3f(0.0f, 0.0f, -0.5f)).z, 1.0f), "setOrthoProjection(rect): z = 0.5 maps to -1, z = -0.5 to +1");
	m.setOrthoProjection(grectf(10.0f, 20.0f, 100.0f, 50.0f), 1.0f, 10.0f);
	HTEST_ASSERT(heqf((m * gvec3f(0.0f, 0.0f, 1.0f)).z, 1.0f) && heqf((m * gvec3f(0.0f, 0.0f, 10.0f)).z, -1.0f) && heqf((m * gvec3f(0.0f, 0.0f, -1.0f)).z, 1.44444f),
		"setOrthoProjection(rect, 1, 10): z = 1 maps to 1, z = 10 to -1, z = -1 to 1.44");
	m.setOrthoProjection(grectf(0.0f, 0.0f, 0.0f, 50.0f));
	HTEST_ASSERT(isinf(m[0]) && isnan(m[12]), "setOrthoProjection() with a width of 0 writes inf and NaN");
}

HTEST_CASE(reflection)
{
	gmat4 m;
	m.setReflection(0.0f, 1.0f, 0.0f, -1.0f);
	HTEST_ASSERT(vec3eqf(m * gvec3f(0.0f, 3.0f, 0.0f), gvec3f(0.0f, -1.0f, 0.0f)), "setReflection(0, 1, 0, -1) reflects across the plane y = 1: (0, 3, 0) maps to (0, -1, 0)");
	gmat4 scaled;
	scaled.setReflection(0.0f, 2.0f, 0.0f, -2.0f);
	HTEST_ASSERT(!gmat4eqf(scaled, m), "setReflection() does not normalize the plane normal: (0, 2, 0, -2) is not the reflection across y = 1");
}

HTEST_CASE(inverseAffine)
{
	gmat4 m;
	m.translate(3.0f, 4.0f, 5.0f);
	m.rotate(1.0f, 2.0f, 3.0f, 30.0f);
	m.scale(2.0f, 0.5f, 3.0f);
	HTEST_ASSERT(gmat4eqf(m * m.inversed(), gmat4()), "inverse() of translate * rotate * scale: M * M.inversed() is the identity");
	gmat4 rotation;
	rotation.setRotation(1.0f, 2.0f, 3.0f, 30.0f);
	HTEST_ASSERT(gmat4eqf(rotation.inversed(), rotation.transposed()), "inverse() of a pure rotation equals the transpose");
}

HTEST_CASE(inverseRotationTranslated)
{
	gmat4 rotation;
	rotation.setRotation(1.0f, 2.0f, 3.0f, 30.0f);
	HTEST_ASSERT(gmat4eqf(rotation * rotation.inversedRotation(), gmat4()), "inverseRotation() inverts a pure rotation");
	gmat4 m;
	m.translate(3.0f, 4.0f, 5.0f);
	m.rotateZ(30.0f);
	HTEST_ASSERT(!gmat4eqf(m * m.inversedRotation(), gmat4()), "inverseRotation() is no inverse when the matrix has a translation");
}

HTEST_CASE(equalityBits)
{
	gmat4 a;
	gmat4 b;
	b[1] = -0.0f;
	HTEST_ASSERT(a != b && !(a == b), "== compares the bits with memcmp: 0.0f and -0.0f differ");
	a[0] = NAN;
	b = a;
	HTEST_ASSERT(a == b, "== compares the bits with memcmp: the same NaN compares equal");
}

HTEST_CASE(typeProperties)
{
	HTEST_ASSERT(sizeof(gmat4) == 64 && std::is_standard_layout<gmat4>::value && !std::is_trivially_copyable<gmat4>::value, "gmat4 is 64 bytes, standard layout and not trivially copyable (user-provided operator=)");
}

HTEST_SUITE_END
