/// @file
/// 
/// @copyright This program is free software; you can redistribute it and/or modify it under
/// the terms of the BSD license: http://opensource.org/licenses/BSD-3-Clause

#ifndef GTYPES_UTIL_H
#define GTYPES_UTIL_H

/// @brief Converts degrees into radians.
/// @param[in] degrees Angle in degrees.
/// @return Angle in radians.
#define DEG_TO_RAD(degrees) ((degrees) * 0.01745329251994329576923690768489)
/// @brief Converts radians into degrees.
/// @param[in] radians Angle in radians.
/// @return Angle in degrees.
#define RAD_TO_DEG(radians) ((radians) * 57.295779513082320876798154814105)
/// @brief Converts degrees into radians.
/// @param[in] degrees Angle in degrees.
/// @return Angle in radians.
#define DEG_TO_RAD_F(degrees) ((degrees) * 0.01745329251994329576923690768489f)
/// @brief Converts radians into degrees.
/// @param[in] radians Angle in radians.
/// @return Angle in degrees.
#define RAD_TO_DEG_F(radians) ((radians) * 57.295779513082320876798154814105f)

/// @brief gtypes e-tolerance.
#define G_E_TOLERANCE 0.000001

/// @brief Defined when the product of two Matrix4s is computed with SSE: in MSVC builds for x64, and for x86 with SSE (the default), whose
/// scalar float math uses SSE as well. The SSE code does the same operations in the same order as the scalar code, so the results are the
/// same; MSVC does not vectorize the scalar code itself.
/// @note Clang gets the scalar code on every target: it vectorizes it itself, and on arm64 it fuses the multiplications and additions of
/// each expression, which hand-written NEON code would have to repeat exactly. Defining GTYPES_NO_SSE switches the SSE code off.
#if !defined(GTYPES_NO_SSE) && defined(_MSC_VER) && !defined(__clang__) && ((defined(_M_X64) && !defined(_M_ARM64EC)) || (defined(_M_IX86_FP) && _M_IX86_FP >= 1))
#define GTYPES_SSE
#endif

#endif
