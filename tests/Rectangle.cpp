#define _HTEST_LIB gtypes
#define _HTEST_CLASS Rectangle
#include <math.h>
#include <type_traits>

#include <gtypes/Rectangle.h>
#include <gtypes/Vector2.h>
#include <htest/htest.h>

#define E_TOLRANCE 0.0001f

// optimized builds see the division by the height 0 in getAspect() that a case checks on purpose (C4723)
#ifdef _MSC_VER
#pragma warning(disable : 4723)
#endif

HTEST_SUITE_BEGIN

HTEST_CASE(assignment)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.x == 1 && r.y == 2 && r.w == 3 && r.h == 4, "constructor assignment");
	r.set(2, 3, 4, 5);
	HTEST_ASSERT(r.x == 2 && r.y == 3 && r.w == 4 && r.h == 5, "set()");
}

HTEST_CASE(getPosition)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.getPosition().x == 1 && r.getPosition().y == 2, "");
}

HTEST_CASE(setPosition)
{
	grectf r(1, 2, 3, 4);
	r.setPosition(5, 6);
	HTEST_ASSERT(r.getPosition().x == 5 && r.getPosition().y == 6, "setPosition(float, float)");
	r.setPosition(gvec2f(7, 8));
	HTEST_ASSERT(r.getPosition().x == 7 && r.getPosition().y == 8, "setPosition(gvec2f)");
}

HTEST_CASE(getSize)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.getSize().x == 3 && r.getSize().y == 4, "");
}

HTEST_CASE(setSize)
{
	grectf r(1, 2, 3, 4);
	r.setSize(5, 6);
	HTEST_ASSERT(r.getSize().x == 5 && r.getSize().y == 6, "setSize(float, float)");
	r.setSize(gvec2f(7, 8));
	HTEST_ASSERT(r.getSize().x == 7 && r.getSize().y == 8, "setSize(gvec2f)");
}

HTEST_CASE(getCenter)
{
	grectf r(2, 2, 2, 2);
	HTEST_ASSERT(r.getCenter().x == 3 && r.getCenter().y == 3, "");
}

HTEST_CASE(getAspect)
{
	grectf r(0, 0, 4, 2);
	HTEST_ASSERT(r.getAspect() == 2, "");
}

HTEST_CASE(getTopLeft)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.getTopLeft().x == 1 && r.getTopLeft().y == 2, "");
}

HTEST_CASE(getTopRight)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.getTopRight().x == 4 && r.getTopRight().y == 2, "");
}

HTEST_CASE(getBottomLeft)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.getBottomLeft().x == 1 && r.getBottomLeft().y == 6, "");
}

HTEST_CASE(getBottomRight)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.getBottomRight().x == 4 && r.getBottomRight().y == 6, "");
}

HTEST_CASE(leftRightTopBottom)
{
	grectf r(1, 2, 3, 4);
	HTEST_ASSERT(r.left() == 1, "left()");
	HTEST_ASSERT(r.right() == 4, "right()");
	HTEST_ASSERT(r.top() == 2, "top()");
	HTEST_ASSERT(r.bottom() == 6, "bottom()");
}

HTEST_CASE(clipped)
{
	grectf r1(0, 0, 4, 4);
	grectf r2(1, 1, 4, 4);
	r2 = r2.clipped(r1);
	HTEST_ASSERT(r2.x >= r1.x && r2.x + r2.w <= r1.x + r1.w &&
		r2.y >= r1.y && r2.y + r2.h <= r1.y + r1.h, "");
}

HTEST_CASE(clip)
{
	grectf r1(0, 0, 4, 4);
	grectf r2(1, 1, 4, 4);
	r2.clip(r1);
	HTEST_ASSERT(r2.x >= r1.x && r2.x + r2.w <= r1.x + r1.w &&
		r2.y >= r1.y && r2.y + r2.h <= r1.y + r1.h, "");
}

HTEST_CASE(intersection)
{
	grectf r1(0, 0, 4, 4);
	grectf r2(3, 3, 2, 2);
	HTEST_ASSERT(r2.intersects(r1), "");
}

HTEST_CASE(contains)
{
	grectf r1(0, 0, 4, 4);
	grectf r2(1, 1, 2, 2);
	HTEST_ASSERT(r1.contains(r2), "");
}

HTEST_CASE(pointInside)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(1, 2);
	HTEST_ASSERT(r.isPointInside(v), "isPointInside(gvec2f)");
	HTEST_ASSERT(r.isPointInside(v.x, v.y), "isPointInside(float, float)");
}

HTEST_CASE(addition)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(1, 2);
	grectf r1 = r + v;
	HTEST_ASSERT(r1.x == 1 && r1.y == 2, "");
}

HTEST_CASE(substraction)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(1, 2);
	grectf r1 = r - v;
	HTEST_ASSERT(r1.x == -1 && r1.y == -2, "");
}

HTEST_CASE(multiplication)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(2, 4);
	grectf r1 = r * v;
	HTEST_ASSERT(r1.w == 8 && r1.h == 16, "operator*(vector)");
	r1 = r * 2;
	HTEST_ASSERT(r1.w == 8 && r1.h == 8, "operator*(float)");
}

HTEST_CASE(division)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(2, 4);
	grectf r1 = r / v;
	HTEST_ASSERT(r1.w == 2 && r1.h == 1, "operator/(vector)");
	r1 = r / 2;
	HTEST_ASSERT(r1.w == 2 && r1.h == 2, "operator/(float)");
}

HTEST_CASE(additionAssign)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(1, 2);
	r += v;
	HTEST_ASSERT(r.x == 1 && r.y == 2, "");
}

HTEST_CASE(substractionAssign)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(1, 2);
	r -= v;
	HTEST_ASSERT(r.x == -1 && r.y == -2, "");
}

HTEST_CASE(multiplicationAssign)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(2, 4);
	r *= v;
	HTEST_ASSERT(r.w == 8 && r.h == 16, "operator*=(vector)");
	r = grectf(0, 0, 4, 4);
	r *= 2;
	HTEST_ASSERT(r.w == 8 && r.h == 8, "operator*=(float)");
}

HTEST_CASE(divisionAssign)
{
	grectf r(0, 0, 4, 4);
	gvec2f v(2, 4);
	r /= v;
	HTEST_ASSERT(r.w == 2 && r.h == 1, "operator/=(vector)");
	r = grectf(0, 0, 4, 4);
	r /= 2;
	HTEST_ASSERT(r.w == 2 && r.h == 2, "operator/=(float)");
}

HTEST_CASE(equal)
{
	grectf r1(0, 0, 4, 4);
	grectf r2(0, 0, 4, 4);
	HTEST_ASSERT(r1 == r2, "");
}

HTEST_CASE(notEqual)
{
	grectf r1(0, 0, 4, 4);
	grectf r2(0, 0, 4, 3);
	HTEST_ASSERT(r1 != r2, "");
}

HTEST_CASE(pointInsideEdges)
{
	grectf r(0.0f, 0.0f, 4.0f, 4.0f);
	HTEST_ASSERT(r.isPointInside(0.0f, 0.0f), "isPointInside(): the left and top edges are inside");
	HTEST_ASSERT(!r.isPointInside(4.0f, 0.0f) && !r.isPointInside(0.0f, 4.0f) && !r.isPointInside(4.0f, 4.0f), "isPointInside(): the right and bottom edges are outside");
}

HTEST_CASE(intersectsTouching)
{
	HTEST_ASSERT(!grectf(0.0f, 0.0f, 4.0f, 4.0f).intersects(grectf(4.0f, 0.0f, 4.0f, 4.0f)), "intersects() is false for rectangles that only touch");
}

HTEST_CASE(containsEdges)
{
	grectf r(0.0f, 0.0f, 4.0f, 4.0f);
	HTEST_ASSERT(r.contains(r) && r.contains(grectf(0.0f, 0.0f, 2.0f, 2.0f)), "contains() includes the edges: a rectangle contains itself and an inner one that shares an edge");
	HTEST_ASSERT(!r.contains(grectf(4.0f, 0.0f, 4.0f, 4.0f)) && !r.contains(grectf(2.0f, 2.0f, 4.0f, 4.0f)), "contains() is false for a neighbor that only touches and for a rectangle that only overlaps");
}

HTEST_CASE(clipResults)
{
	HTEST_ASSERT(grectf(-1.0f, -1.0f, 4.0f, 4.0f).clipped(grectf(0.0f, 0.0f, 2.0f, 2.0f)) == grectf(0.0f, 0.0f, 2.0f, 2.0f), "clip() of overlapping rectangles gives the common area");
	HTEST_ASSERT(grectf(10.0f, 10.0f, 2.0f, 2.0f).clipped(grectf(0.0f, 0.0f, 4.0f, 4.0f)) == grectf(10.0f, 10.0f, -6.0f, -6.0f), "clip() of rectangles that do not overlap leaves a negative size");
}

HTEST_CASE(rescale)
{
	HTEST_ASSERT(grectf(1.0f, 2.0f, 3.0f, 4.0f).rescaled(2) == grectf(2.0f, 4.0f, 6.0f, 8.0f), "rescaled() scales the position too");
	HTEST_ASSERT(grectf(1.0f, 2.0f, 3.0f, 4.0f) * 2 == grectf(1.0f, 2.0f, 6.0f, 8.0f), "operator* scales the size only");
}

HTEST_CASE(nonAxisAligned)
{
	gvec2f topLeft(0.0f, 0.0f);
	gvec2f topRight(4.0f, 0.0f);
	gvec2f bottomLeft(0.0f, 4.0f);
	gvec2f bottomRight(4.0f, 4.0f);
	HTEST_ASSERT(grectf::isPointInNonAxisAlignedRectangle(topLeft, topRight, bottomLeft, bottomRight, gvec2f(2.0f, 2.0f)), "isPointInNonAxisAlignedRectangle() with the corners in y-down orientation");
	HTEST_ASSERT(!grectf::isPointInNonAxisAlignedRectangle(bottomLeft, bottomRight, topLeft, topRight, gvec2f(2.0f, 2.0f)), "isPointInNonAxisAlignedRectangle() reports the center as outside when the corners are given in y-up orientation");
	HTEST_ASSERT(grectf::isPointInNonAxisAlignedRectangle(topLeft, topRight, bottomLeft, bottomRight, gvec2f(0.0f, 2.0f)) &&
		grectf::isPointInNonAxisAlignedRectangle(topLeft, topRight, bottomLeft, bottomRight, gvec2f(2.0f, 0.0f)), "isPointInNonAxisAlignedRectangle(): points on the left and top sides are inside");
	HTEST_ASSERT(!grectf::isPointInNonAxisAlignedRectangle(topLeft, topRight, bottomLeft, bottomRight, gvec2f(4.0f, 2.0f)) &&
		!grectf::isPointInNonAxisAlignedRectangle(topLeft, topRight, bottomLeft, bottomRight, gvec2f(2.0f, 4.0f)), "isPointInNonAxisAlignedRectangle(): points on the right and bottom sides are outside");
}

HTEST_CASE(zeroSize)
{
	grectf r(0.0f, 0.0f, 4.0f, 4.0f);
	grectf inner(1.0f, 1.0f, 0.0f, 0.0f);
	HTEST_ASSERT(!inner.isPointInside(1.0f, 1.0f), "isPointInside() of a zero-size rectangle is false");
	HTEST_ASSERT(r.intersects(inner) && !r.intersects(grectf(0.0f, 0.0f, 0.0f, 0.0f)), "intersects(): true for a zero-size rectangle strictly inside, false for grectf(0, 0, 0, 0)");
	HTEST_ASSERT(r.contains(inner), "contains() of a zero-size rectangle inside is true");
}

HTEST_CASE(negativeSize)
{
	grectf r(4.0f, 4.0f, -4.0f, -4.0f);
	HTEST_ASSERT(!r.isPointInside(2.0f, 2.0f) && r.right() == 0.0f, "a negative size is stored as given and not normalized");
}

HTEST_CASE(aspect)
{
	HTEST_ASSERT(heqf(grecti(0, 0, 4, 3).getAspect(), 1.33333f) && isinf(grecti(0, 0, 4, 0).getAspect()) && isnan(grectf(0.0f, 0.0f, 0.0f, 0.0f).getAspect()),
		"getAspect() is (float)w / h: 1.33333 for (4, 3), inf for a height of 0, NaN for a zero rectangle");
}

HTEST_CASE(intRectangle)
{
	HTEST_ASSERT(grecti(0, 0, 5, 5).getCenter() == gvec2i(2, 2) && grecti(0, 0, -5, -5).centerX() == -2, "getCenter() and centerX() of an int rectangle truncate toward zero");
	grecti truncated = grectf(1.9f, 2.9f, 3.9f, 4.9f);
	HTEST_ASSERT(truncated == grecti(1, 2, 3, 4), "converting between element types truncates silently");
}

HTEST_CASE(typeProperties)
{
	HTEST_ASSERT(sizeof(grectf) == 16 && std::is_standard_layout<grectf>::value && std::is_trivially_copyable<grectf>::value, "grectf is 16 bytes, standard layout and trivially copyable");
}

HTEST_SUITE_END
