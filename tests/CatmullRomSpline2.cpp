#define _HTEST_LIB gtypes
#define _HTEST_CLASS CatmullRomSpline2
#include <vector>

#include <gtypes/CatmullRomSpline2.h>
#include <gtypes/Vector2.h>
#include <htest/htest.h>

static const std::vector<gvec2f> cornerPath = { gvec2f(0.0f, 0.0f), gvec2f(10.0f, 0.0f), gvec2f(10.0f, 10.0f) };

static bool vec2eqf(const gvec2f& v1, const gvec2f& v2)
{
	return (heqf(v1.x, v2.x) && heqf(v1.y, v2.y));
}

static gcrs2 makeCorner(bool closed, double curvature, int samples)
{
	return gcrs2(cornerPath, closed, curvature, samples, gvec2f(0.0f, 0.0f), gvec2f(0.0f, 0.0f));
}

HTEST_SUITE_BEGIN

HTEST_CASE(defaultConstructor)
{
	gcrs2 spline;
	HTEST_ASSERT(spline.getPoints().size() == 0 && !spline.isClosed() && spline.getLength() == 0.0, "a default-constructed spline has no points, is open and has length 0");
	HTEST_ASSERT(spline.calcPosition(0.5) == gvec2f(0.0f, 0.0f), "calcPosition() of a spline without points is the null vector");
}

HTEST_CASE(controlPoints)
{
	std::vector<gvec2f> closedPoints = { cornerPath[2], cornerPath[0], cornerPath[1], cornerPath[2], cornerPath[0], cornerPath[1] };
	gcrs2 closed(cornerPath, true, 0.5, 16, gvec2f(0.0f, 5.0f), gvec2f(5.0f, 0.0f));
	HTEST_ASSERT(closed.isClosed() && closed.getPoints() == closedPoints, "set() of a closed spline builds [v[n-1], v[0] ... v[n-1], v[0], v[1]] and ignores t1 and t2");
	std::vector<gvec2f> openPoints = { cornerPath[0], cornerPath[0], cornerPath[1], cornerPath[2], cornerPath[2] };
	gcrs2 open(cornerPath.data(), 3, false, 0.5, 16, gvec2f(0.0f, 0.0f), gvec2f(0.0f, 0.0f));
	HTEST_ASSERT(open.getPoints() == openPoints, "set() of an open spline with a null t1 builds [v[0], v[0] ... v[n-1], v[n-1]]");
	closed.set(cornerPath, false, 0.5, 16, gvec2f(0.0f, 0.0f), gvec2f(0.0f, 0.0f));
	HTEST_ASSERT(!closed.isClosed() && closed.getPoints() == openPoints && closed.getLength() == open.getLength(), "set() rebuilds the whole spline");
	std::vector<gvec2f> tangentPoints = { cornerPath[1] - gvec2f(0.0f, 10.0f), cornerPath[0], cornerPath[1], cornerPath[2], cornerPath[1] + gvec2f(10.0f, 0.0f) };
	gcrs2 tangents(cornerPath, false, 0.5, 16, gvec2f(0.0f, 5.0f), gvec2f(5.0f, 0.0f));
	HTEST_ASSERT(tangents.getPoints() == tangentPoints, "set() of an open spline with t1 builds [v[1] - t1 * 2, v[0] ... v[n-1], v[n-2] + t2 * 2]");
	HTEST_ASSERT(vec2eqf((tangents.calcPosition(0.000001) - tangents.calcPosition(0.0)).normalized(), gvec2f(0.0f, 1.0f)), "with t1 (0, 5) the direction of travel at t = 0 is (0, 1)");
}

HTEST_CASE(onePoint)
{
	std::vector<gvec2f> point = { gvec2f(3.0f, 4.0f) };
	gcrs2 spline(point, false, 0.5, 16, gvec2f(0.0f, 0.0f), gvec2f(0.0f, 0.0f));
	HTEST_ASSERT(spline.getLength() == 0.0 && spline.calcPosition(0.0) == point[0] && spline.calcPosition(0.6) == point[0], "a spline of one point has length 0 and every position is that point");
}

HTEST_CASE(samples)
{
	HTEST_ASSERT(heqd(makeCorner(false, 0.5, 1).getLength(), 20.0) && heqd(makeCorner(false, 0.5, 2).getLength(), 20.1556) && heqd(makeCorner(false, 0.5, 16).getLength(), 20.4032) &&
		heqd(makeCorner(false, 0.5, 256).getLength(), 20.4099), "the length is approximated from below: 20.0, 20.1556, 20.4032, 20.4099 for 1, 2, 16, 256 samples on the corner path");
	gcrs2 none = makeCorner(false, 0.5, 0);
	HTEST_ASSERT(none.getLength() == 0.0 && none.calcPosition(0.5) == cornerPath[0] && none.calcPosition(0.9) == cornerPath[0], "samples 0 gives length 0, and every calcPosition() returns the first point");
}

HTEST_CASE(curvature)
{
	HTEST_ASSERT(vec2eqf(makeCorner(false, 0.0, 16).calcPosition(0.25), gvec2f(5.0f, 0.0f)) && vec2eqf(makeCorner(false, 0.5, 16).calcPosition(0.25), gvec2f(5.0f, -0.625f)) &&
		vec2eqf(makeCorner(false, 1.0, 16).calcPosition(0.25), gvec2f(5.0f, -1.25f)) && vec2eqf(makeCorner(false, 2.0, 16).calcPosition(0.25), gvec2f(5.0f, -2.5f)),
		"the position at t = 0.25 on the corner path is (5, 0), (5, -0.625), (5, -1.25), (5, -2.5) for the curvatures 0, 0.5, 1, 2");
}

HTEST_CASE(parameterT)
{
	std::vector<gvec2f> line = { gvec2f(0.0f, 0.0f), gvec2f(10.0f, 0.0f) };
	gcrs2 spline(line, false, 0.5, 16, gvec2f(0.0f, 0.0f), gvec2f(0.0f, 0.0f));
	HTEST_ASSERT(heqd(spline.getLength(), 10.0), "the straight spline (0, 0) (10, 0) has the length 10");
	HTEST_ASSERT(vec2eqf(spline.calcPosition(0.1), gvec2f(0.64f, 0.0f)) && vec2eqf(spline.calcPosition(0.25), gvec2f(2.03125f, 0.0f)) && vec2eqf(spline.calcPosition(0.5), gvec2f(5.0f, 0.0f)),
		"inside a segment t is mapped linearly onto the cubic's own parameter: (0.64, 0), (2.03125, 0), (5, 0) at t = 0.1, 0.25, 0.5");
	HTEST_ASSERT(spline.calcPosition(1.25) == spline.calcPosition(0.25), "calcPosition() replaces t > 1 by its fractional part");
	HTEST_ASSERT(spline.calcPosition(-0.5) == line[0], "calcPosition() of a negative t is the first point");
	HTEST_ASSERT(vec2eqf(makeCorner(true, 0.5, 16).calcPosition(1.0), cornerPath[0]), "calcPosition(1.0) of a closed spline is the first point");
}

HTEST_CASE(tangents)
{
	gcrs2 spline = makeCorner(false, 0.5, 16);
	HTEST_ASSERT(vec2eqf(spline.calcTangent(0.3), (spline.calcPosition(0.3 + 0.01) - spline.calcPosition(0.3)).normalized()), "calcTangent(t) is the normalized forward difference calcPosition(t + 0.01) - calcPosition(t)");
	gvec2f tangent = spline.calcTangent(0.4);
	HTEST_ASSERT(spline.calcNormal(0.4) == gvec2f(-tangent.y, tangent.x), "calcNormal() is calcTangent() turned a quarter: (-tangent.y, tangent.x)");
	HTEST_ASSERT(vec2eqf(spline.calcStaticTangent(0.25), gvec2f(1.0f, 0.0f)) && vec2eqf(spline.calcStaticTangent(0.75), gvec2f(0.0f, 1.0f)), "calcStaticTangent() is the normalized chord of the segment that contains t");
	HTEST_ASSERT(vec2eqf(spline.calcStaticTangent(1.75), gvec2f(1.0f, 0.0f)) && vec2eqf(spline.calcStaticTangent(-0.5), gvec2f(1.0f, 0.0f)), "calcStaticTangent() does not wrap t > 1: a t outside the table gives segment 0");
	gcrs2 closed = makeCorner(true, 0.5, 16);
	HTEST_ASSERT(vec2eqf(closed.calcTangent(0.995), (closed.calcPosition(0.995 + 0.01) - closed.calcPosition(0.995)).normalized()), "calcTangent() of a closed spline is computed for t > 0.989 as well");
	HTEST_ASSERT(vec2eqf(closed.calcStaticTangent(0.95), gvec2f(-0.707107f, -0.707107f)), "the last segment of a closed spline runs from v[n-1] back to v[0]");
}

HTEST_CASE(repeatedCalls)
{
	gcrs2 spline = makeCorner(false, 0.5, 16);
	gvec2f position = spline.calcPosition(0.3);
	gvec2f staticTangent = spline.calcStaticTangent(0.3);
	spline.calcPosition(0.9);
	spline.calcStaticTangent(0.9);
	HTEST_ASSERT(spline.calcPosition(0.3) == position && spline.calcStaticTangent(0.3) == staticTangent, "the results of calcPosition() and calcStaticTangent() do not depend on earlier calls");
}

HTEST_SUITE_END
