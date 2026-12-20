#define _HTEST_LIB gtypes
#define _HTEST_CLASS Vector4
#include <type_traits>

#include <gtypes/Vector4.h>
#include <htest/htest.h>

HTEST_SUITE_BEGIN

HTEST_CASE(defaultValues)
{
	gvec4f v;
	HTEST_ASSERT(v.x == 0.0f && v.y == 0.0f && v.z == 0.0f && v.w == 0.0f, "a default-constructed vector is null");
}

HTEST_CASE(compoundCopy)
{
	gvec4f a(1.0f, 1.0f, 1.0f, 1.0f);
	gvec4f b(1.0f, 2.0f, 3.0f, 4.0f);
	(a += b) += b;
	HTEST_ASSERT(a == gvec4f(2.0f, 3.0f, 4.0f, 5.0f), "the compound operators return a copy: (a += b) += b adds b to a once");
}

HTEST_CASE(typeProperties)
{
	HTEST_ASSERT(sizeof(gvec4f) == 16 && std::is_standard_layout<gvec4f>::value && std::is_trivially_copyable<gvec4f>::value, "gvec4f is 16 bytes, standard layout and trivially copyable");
}

HTEST_SUITE_END
