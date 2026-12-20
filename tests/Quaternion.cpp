#define _HTEST_LIB gtypes
#define _HTEST_CLASS Quaternion
#include <type_traits>

#include <gtypes/constants.h>
#include <gtypes/gtypesUtil.h>
#include <gtypes/Matrix3.h>
#include <gtypes/Matrix4.h>
#include <gtypes/Quaternion.h>
#include <gtypes/Vector3.h>
#include <htest/htest.h>

static bool quateqf(const gquat& q1, const gquat& q2)
{
	return (heqf(q1.x, q2.x) && heqf(q1.y, q2.y) && heqf(q1.z, q2.z) && heqf(q1.w, q2.w));
}

static bool vec3eqf(const gvec3f& v1, const gvec3f& v2)
{
	return (heqf(v1.x, v2.x) && heqf(v1.y, v2.y) && heqf(v1.z, v2.z));
}

static bool gmat3eqf(const gmat3& m1, const gmat3& m2)
{
	for_iter (i, 0, 9)
	{
		if (!heqf(m1[i], m2[i]))
		{
			return false;
		}
	}
	return true;
}

static bool gmat4eqf(const gmat4& m1, const gmat4& m2)
{
	for_iter (i, 0, 16)
	{
		if (!heqf(m1[i], m2[i]))
		{
			return false;
		}
	}
	return true;
}

HTEST_SUITE_BEGIN

HTEST_CASE(defaultValues)
{
	gquat q;
	HTEST_ASSERT(q.x == 1.0f && q.y == 1.0f && q.z == 1.0f && q.w == 1.0f && q.length() == 2.0f, "a default-constructed Quaternion is (1, 1, 1, 1) with length 2");
}

HTEST_CASE(fromAxisAngle)
{
	HTEST_ASSERT(quateqf(gquat::fromAxisAngle(0.0f, 0.0f, 1.0f, 90.0f), gquat(0.0f, 0.0f, 0.707107f, 0.707107f)), "fromAxisAngle(0, 0, 1, 90) is (0, 0, 0.707107, 0.707107)");
	HTEST_ASSERT(quateqf(gquat::fromAxisAngle(0.0f, 0.0f, 3.0f, 90.0f), gquat::fromAxisAngle(0.0f, 0.0f, 1.0f, 90.0f)), "fromAxisAngle() normalizes the axis");
	HTEST_ASSERT(quateqf(gquat::fromAxisAngle(0.0f, 0.0f, 0.0f, 90.0f), gquat(0.0f, 0.0f, 0.0f, 0.707107f)), "fromAxisAngle() with a null axis gives (0, 0, 0, cos(angle / 2))");
}

HTEST_CASE(fromEulerAngles)
{
	gquat quarter = gquat::fromEulerAngles((float)G_PI_2, 0.0f, 0.0f);
	HTEST_ASSERT(quateqf(quarter, gquat(0.0f, -0.707107f, 0.0f, 0.707107f)) && quateqf(quarter, gquat::fromAxisAngle(0.0f, 1.0f, 0.0f, -90.0f)),
		"fromEulerAngles(pi / 2, 0, 0) is (0, -0.707107, 0, 0.707107), the same as fromAxisAngle(0, 1, 0, -90)");
	HTEST_ASSERT(quateqf(gquat::fromEulerAngles(0.0f, 0.4f, 0.0f), gquat::fromAxisAngle(1.0f, 0.0f, 0.0f, (float)-RAD_TO_DEG(0.4))) &&
		quateqf(gquat::fromEulerAngles(0.0f, 0.0f, 0.4f), gquat::fromAxisAngle(0.0f, 0.0f, 1.0f, (float)-RAD_TO_DEG(0.4))), "fromEulerAngles(): pitch is fromAxisAngle(1, 0, 0, -angle), roll is fromAxisAngle(0, 0, 1, -angle)");
	gquat yaw = gquat::fromAxisAngle(0.0f, 1.0f, 0.0f, (float)-RAD_TO_DEG(0.3));
	gquat pitch = gquat::fromAxisAngle(1.0f, 0.0f, 0.0f, (float)-RAD_TO_DEG(0.5));
	gquat roll = gquat::fromAxisAngle(0.0f, 0.0f, 1.0f, (float)-RAD_TO_DEG(0.7));
	HTEST_ASSERT(quateqf(gquat::fromEulerAngles(0.3f, 0.5f, 0.7f), yaw * pitch * roll), "fromEulerAngles(yaw, pitch, roll) is the product y * p * r");
	HTEST_ASSERT(quateqf(gquat::fromEulerAngles(90.0f, 0.0f, 0.0f), gquat::fromAxisAngle(0.0f, 1.0f, 0.0f, (float)-RAD_TO_DEG(90.0))), "fromEulerAngles() takes radians: fromEulerAngles(90, 0, 0) is a rotation by 90 radians");
}

HTEST_CASE(products)
{
	gquat i(1.0f, 0.0f, 0.0f, 0.0f);
	gquat j(0.0f, 1.0f, 0.0f, 0.0f);
	HTEST_ASSERT(i * j == gquat(0.0f, 0.0f, 1.0f, 0.0f) && j * i == gquat(0.0f, 0.0f, -1.0f, 0.0f), "operator* is the Hamilton product: i * j is k, j * i is -k");
	gquat a = gquat::fromAxisAngle(1.0f, 2.0f, 3.0f, 40.0f);
	gquat b = gquat::fromAxisAngle(0.0f, 1.0f, 0.0f, 70.0f);
	gquat product = a;
	product *= b;
	HTEST_ASSERT(product == a * b, "a *= b multiplies from the right: a = a * b");
	HTEST_ASSERT(gmat3eqf((a * b).mat3(), b.mat3() * a.mat3()), "(a * b).mat3() is b.mat3() * a.mat3(): the left factor is applied to a vector first");
}

HTEST_CASE(matrices)
{
	gquat q = gquat::fromAxisAngle(0.0f, 0.0f, 1.0f, 90.0f);
	HTEST_ASSERT(vec3eqf(q.mat3() * gvec3f(1.0f, 0.0f, 0.0f), gvec3f(0.0f, -1.0f, 0.0f)) && vec3eqf(q.mat4(gvec3f(0.0f, 0.0f, 0.0f)) * gvec3f(1.0f, 0.0f, 0.0f), gvec3f(0.0f, -1.0f, 0.0f)),
		"fromAxisAngle(0, 0, 1, 90).mat3() and .mat4(position) map (1, 0, 0) to (0, -1, 0)");
	gvec3f axis(1.0f, 2.0f, 3.0f);
	q = gquat::fromAxisAngle(axis, 40.0f);
	gmat3 rotation3;
	rotation3.setRotation3D(axis, -40.0f);
	HTEST_ASSERT(gmat3eqf(q.mat3(), rotation3), "mat3() of fromAxisAngle(axis, a) is Matrix3::setRotation3D(axis, -a)");
	gmat4 rotation4;
	rotation4.setRotation(axis, -40.0f);
	HTEST_ASSERT(gmat3eqf(gmat3(q.mat4(gvec3f(4.0f, 5.0f, 6.0f))), gmat3(rotation4)), "mat4(position) of fromAxisAngle(axis, a) has the rotation part of Matrix4::setRotation(axis, -a)");
}

HTEST_CASE(eulerMatrix)
{
	gmat4 m;
	m.rotateZ((float)RAD_TO_DEG(0.7));
	m.rotateX((float)RAD_TO_DEG(0.5));
	m.rotateY((float)RAD_TO_DEG(0.3));
	HTEST_ASSERT(gmat4eqf(gquat::fromEulerAngles(0.3f, 0.5f, 0.7f).mat4(gvec3f()), m), "fromEulerAngles(yaw, pitch, roll).mat4() is rotateZ(roll), rotateX(pitch), rotateY(yaw): yaw is applied to a vector first");
	gmat4 y;
	y.setRotationY(90.0f);
	HTEST_ASSERT(gmat4eqf(gquat::fromEulerAngles((float)G_PI_2, 0.0f, 0.0f).mat4(gvec3f()), y), "fromEulerAngles(pi / 2, 0, 0).mat4(gvec3f()) equals Matrix4::setRotationY(90)");
}

HTEST_CASE(slerpLinearBranch)
{
	gquat identity(0.0f, 0.0f, 0.0f, 1.0f);
	HTEST_ASSERT(gquat::slerp(identity, identity, 0.25f) == identity, "slerp() of two identity quaternions (dot product 1) takes the linear branch and returns the input");
	HTEST_ASSERT(gquat::slerp(gquat(0.0f, 0.0f, 1.0f, 1.0f), gquat(0.0f, 1.0f, 1.0f, 1.0f), 0.25f) == gquat(0.0f, 0.25f, 1.0f, 1.0f),
		"slerp() with a dot product above 1: acosf() gives NaN and the linear weights 1 - factor and factor are used");
	HTEST_ASSERT(gquat::slerp(identity, -identity, 0.5f) == gquat(0.0f, 0.0f, 0.0f, 0.0f), "slerp() has no shortest-path handling: a negative dot product is used as it is");
}

HTEST_CASE(typeProperties)
{
	HTEST_ASSERT(sizeof(gquat) == 16 && std::is_standard_layout<gquat>::value && !std::is_trivially_copyable<gquat>::value, "gquat is 16 bytes, standard layout and not trivially copyable (user-provided operator=)");
}

HTEST_SUITE_END
