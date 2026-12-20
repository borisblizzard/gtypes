#define _HTEST_LIB gtypes
#define _HTEST_CLASS CatmullRomSpline3
#include <math.h>
#include <vector>

#include <gtypes/CatmullRomSpline3.h>
#include <gtypes/constants.h>
#include <gtypes/Vector3.h>
#include <htest/htest.h>

static const std::vector<gvec3f> cornerPath = { gvec3f(0.0f, 0.0f, 0.0f), gvec3f(10.0f, 0.0f, 0.0f), gvec3f(10.0f, 10.0f, 0.0f) };

static bool vec3eqf(const gvec3f& v1, const gvec3f& v2)
{
	return (heqf(v1.x, v2.x) && heqf(v1.y, v2.y) && heqf(v1.z, v2.z));
}

static std::vector<gvec3f> halfCircle()
{
	std::vector<gvec3f> result;
	for_iter (i, 0, 7)
	{
		double angle = G_PI * i / 6.0;
		result.push_back(gvec3f((float)(10.0 * cos(angle)), (float)(10.0 * sin(angle)), 0.0f));
	}
	return result;
}

HTEST_SUITE_BEGIN

HTEST_CASE(defaultConstructor)
{
	gcrs3 spline;
	HTEST_ASSERT(spline.getPoints().size() == 0 && !spline.isClosed() && spline.getLength() == 0.0, "a default-constructed spline has no points, is open and has length 0");
	HTEST_ASSERT(spline.calcPosition(0.5) == gvec3f(0.0f, 0.0f, 0.0f), "calcPosition() of a spline without points is the null vector");
}

HTEST_CASE(controlPoints)
{
	std::vector<gvec3f> closedPoints = { cornerPath[2], cornerPath[0], cornerPath[1], cornerPath[2], cornerPath[0], cornerPath[1] };
	gcrs3 closed(cornerPath, true, 0.5, 16, gvec3f(0.0f, 5.0f, 0.0f), gvec3f(5.0f, 0.0f, 0.0f));
	HTEST_ASSERT(closed.isClosed() && closed.getPoints() == closedPoints, "set() of a closed spline builds [v[n-1], v[0] ... v[n-1], v[0], v[1]] and ignores t1 and t2");
	std::vector<gvec3f> openPoints = { cornerPath[0], cornerPath[0], cornerPath[1], cornerPath[2], cornerPath[2] };
	gcrs3 open(cornerPath.data(), 3, false, 0.5, 16, gvec3f(0.0f, 0.0f, 0.0f), gvec3f(0.0f, 0.0f, 0.0f));
	HTEST_ASSERT(open.getPoints() == openPoints, "set() of an open spline with a null t1 builds [v[0], v[0] ... v[n-1], v[n-1]]");
	std::vector<gvec3f> tangentPoints = { cornerPath[1] - gvec3f(0.0f, 10.0f, 0.0f), cornerPath[0], cornerPath[1], cornerPath[2], cornerPath[1] + gvec3f(10.0f, 0.0f, 0.0f) };
	gcrs3 tangents(cornerPath, false, 0.5, 16, gvec3f(0.0f, 5.0f, 0.0f), gvec3f(5.0f, 0.0f, 0.0f));
	HTEST_ASSERT(tangents.getPoints() == tangentPoints, "set() of an open spline with t1 builds [v[1] - t1 * 2, v[0] ... v[n-1], v[n-2] + t2 * 2]");
}

HTEST_CASE(parameterT)
{
	std::vector<gvec3f> line = { gvec3f(0.0f, 0.0f, 0.0f), gvec3f(10.0f, 0.0f, 0.0f) };
	gcrs3 spline(line, false, 0.5, 16, gvec3f(0.0f, 0.0f, 0.0f), gvec3f(0.0f, 0.0f, 0.0f));
	HTEST_ASSERT(heqd(spline.getLength(), 10.0), "the straight spline (0, 0, 0) (10, 0, 0) has the length 10");
	HTEST_ASSERT(vec3eqf(spline.calcPosition(0.1), gvec3f(0.64f, 0.0f, 0.0f)) && vec3eqf(spline.calcPosition(0.25), gvec3f(2.03125f, 0.0f, 0.0f)) && vec3eqf(spline.calcPosition(0.5), gvec3f(5.0f, 0.0f, 0.0f)),
		"inside a segment t is mapped linearly onto the cubic's own parameter: x is 0.64, 2.03125, 5 at t = 0.1, 0.25, 0.5");
	HTEST_ASSERT(spline.calcPosition(1.25) == spline.calcPosition(0.25), "calcPosition() replaces t > 1 by its fractional part");
	HTEST_ASSERT(spline.calcPosition(-0.5) == line[0], "calcPosition() of a negative t is the first point");
	HTEST_ASSERT(vec3eqf(spline.calcTangent(0.3), (spline.calcPosition(0.3 + 0.01) - spline.calcPosition(0.3)).normalized()), "calcTangent(t) is the normalized forward difference calcPosition(t + 0.01) - calcPosition(t)");
}

HTEST_CASE(normal)
{
	std::vector<gvec3f> points = halfCircle();
	gcrs3 spline(points, false, 0.5, 16, gvec3f(0.0f, 0.0f, 0.0f), gvec3f(0.0f, 0.0f, 0.0f));
	gvec3f e1 = spline.calcTangent(0.5);
	gvec3f e2 = (spline.calcTangent(0.5) - spline.calcTangent(0.5 + 0.03)).normalized();
	gvec3f normal = spline.calcNormal(0.5);
	HTEST_ASSERT(vec3eqf(normal, e1.cross(e2).normalized()), "calcNormal(t) is normalized(e1 cross e2) with e1 = calcTangent(t) and e2 = normalized(calcTangent(t) - calcTangent(t + 0.03))");
	HTEST_ASSERT(heqf(normal.x, 0.0f) && heqf(normal.y, 0.0f) && heqf(habs(normal.z), 1.0f), "calcNormal() of a half circle in the XY plane is (0, 0, -1) or (0, 0, 1): perpendicular to the plane of the bend");
	std::vector<gvec3f> reversedPoints(points.rbegin(), points.rend());
	gcrs3 reversed(reversedPoints, false, 0.5, 16, gvec3f(0.0f, 0.0f, 0.0f), gvec3f(0.0f, 0.0f, 0.0f));
	HTEST_ASSERT(vec3eqf(reversed.calcNormal(0.5), -normal), "calcNormal() of the half circle traveled the other way is the opposite vector");
	HTEST_ASSERT(spline.calcNormal(1.5) == spline.calcNormal(0.5), "calcNormal() of the 3D class wraps t > 1 itself");
	std::vector<gvec3f> line = { gvec3f(0.0f, 0.0f, 0.0f), gvec3f(10.0f, 0.0f, 0.0f), gvec3f(20.0f, 0.0f, 0.0f) };
	gcrs3 straight(line, false, 0.5, 16, gvec3f(0.0f, 0.0f, 0.0f), gvec3f(0.0f, 0.0f, 0.0f));
	HTEST_ASSERT(straight.calcNormal(0.5).isNull(), "calcNormal() on a straight part is the null vector");
}

HTEST_SUITE_END
