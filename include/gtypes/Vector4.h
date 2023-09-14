/// @file
/// @version 3.0
/// 
/// @section LICENSE
/// 
/// This program is free software; you can redistribute it and/or modify it under
/// the terms of the BSD license: http://opensource.org/licenses/BSD-3-Clause
/// 
/// @section DESCRIPTION
/// 
/// Represents a 4D vector.

#ifndef GTYPES_VECTOR_4_H
#define GTYPES_VECTOR_4_H

#include <math.h>

#include "gtypesExport.h"
#include "Rectangle.h"
#include "Vector2.h"
#include "Vector3.h"

namespace gtypes
{
	/// @brief Represents a 4D vector.
	template <typename T>
	class Vector4
	{
	public:
		/// @brief X coordinate.
		T x;
		/// @brief Y coordinate.
		T y;
		/// @brief Z coordinate.
		T z;
		/// @brief W coordinate.
		T w;

		/// @brief Basic constructor.
		inline Vector4() :
			x(0),
			y(0),
			z(0),
			w(0)
		{
		}
		/// @brief Advanced copy constructor.
		template <typename S>
		inline Vector4(const Vector4<S>& other) :
			x((T)other.x),
			y((T)other.y),
			z((T)other.z),
			w((T)other.w)
		{
		}
		/// @brief Constructor.
		/// @param[in] x X coordinate.
		/// @param[in] y Y coordinate.
		/// @param[in] z Z coordinate.
		/// @param[in] w W coordinate.
		inline Vector4(T x, T y, T z, T w) :
			x(x),
			y(y),
			z(z),
			w(w)
		{
		}
		/// @brief Constructor.
		/// @param[in] v Vector3.
		/// @param[in] w W coordinate.
		inline Vector4(const Vector3<T>& v, T w) :
			x(v.x),
			y(v.y),
			z(v.z),
			w(w)
		{
		}
		/// @brief Constructor.
		/// @param[in] v Vector2.
		/// @param[in] z Z coordinate.
		/// @param[in] w W coordinate.
		inline Vector4(const Vector2<T>& v, T z, T w) :
			x(v.x),
			y(v.y),
			z(z),
			w(w)
		{
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] x X coordinate.
		/// @param[in] y Y coordinate.
		/// @param[in] z Z coordinate.
		/// @param[in] w W coordinate.
			inline void set(T x, T y, T z, T w)
		{
			this->x = x;
			this->y = y;
			this->z = z;
			this->w = w;
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] v Vector3.
		/// @param[in] w W coordinate.
		inline void set(const Vector3<T>& v, T w)
		{
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			this->w = w;
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] v Vector2.
		/// @param[in] z Z coordinate.
		/// @param[in] w W coordinate.
		inline void set(const Vector2<T>& v, T z, T w)
		{
			this->x = v.x;
			this->y = v.y;
			this->z = z;
			this->w = w;
		}
		/// @brief Constructor.
		/// @param[in] rect Rectangle.
		template <typename S>
		inline Vector4(const Rectangle<S>& rect) :
			x((T)rect.x),
			y((T)rect.y),
			z((T)rect.w),
			w((T)rect.h)
		{
		}

		/// @brief Checks if this is a zero-length vector.
		/// @return True if this is a zero-length vector.
		inline bool isNull() const
		{
			return (this->x == 0 && this->y == 0 && this->z == 0 && this->w == 0);
		}
		
		/// @return Calculates the length of the Vector4.
		inline float length() const
		{
			return (float)sqrtf(this->x * this->x + this->y * this->y + this->z * this->z + this->w * this->w);
		}
		/// @return Calculates the squared length of the Vector4.
		/// @note Use this if you don't need the actual length as it's faster than length().
		/// @see length
		inline float squaredLength() const
		{
			return (this->x * this->x + this->y * this->y + this->z * this->z + this->w * this->w);
		}

		/// @brief Normalizes the current Vector4.
		inline void normalize()
		{
			float length = this->length();
			if (length != 0.0f)
			{
				length = 1.0f / length;
				this->x = (T)(this->x * length);
				this->y = (T)(this->y * length);
				this->z = (T)(this->z * length);
				this->w = (T)(this->w * length);
			}
		}
		/// @brief Creates a normalized Vector4<T> from this Vector4.
		/// @return The normalized Vector4.
		inline Vector4<T> normalized() const
		{
			Vector4<T> result(+this);
			result.normalize();
			return result;
		}
		/// @brief Rotates the current Vector4 by an angle in regards to another Vector4.
		/// @param[in] angle The angle.
		/// @param[in] other The other Vector4.
		/// @note Using Rodrigues' rotation formula.
		inline void rotate(float angle, const Vector4<T>& other)
		{
			double radians = DEG_TO_RAD(angle);
			double sinRadians = sin(radians);
			double cosRadians = cos(radians);
			Vector4<T> unit = other.normalized();
			*this = *this * cosRadians + unit.cross(*this) * sinRadians + unit * (unit.dot(*this) * (1 - cosRadians));
		}
		/// @brief Creates a rotated Vector4 from this Vector4.
		/// @param[in] angle The angle.
		/// @param[in] other The other Vector4.
		/// @return The rotated Vector4.
		inline Vector4<T> rotated(float angle, const Vector4<T>& other) const
		{
			Vector4<T> result(*this);
			result.rotate(angle, other);
			return result;
		}
		/// @brief Calculates the dot-product between this and another Vector4.
		/// @param[in] other The other Vector4.
		/// @return The dot-product.
		inline T dot(const Vector4<T>& other) const
		{
			return (this->x * other.x + this->y * other.y + this->z * other.z + this->w * other.w);
		}

		/// @brief Creates an inverted Vector4.
		/// @return Inverted Vector4.
		inline Vector4<T> operator-() const
		{
			return Vector4<T>(-this->x, -this->y, -this->z, -this->w);
		}
		/// @brief Adds two Vector4s.
		/// @param[in] other The other Vector4.
		/// @return The resulting Vector4.
		template <typename S>
		inline Vector4<T> operator+(const Vector4<S>& other) const
		{
			return Vector4<T>((T)(this->x + other.x), (T)(this->y + other.y), (T)(this->z + other.z), (T)(this->w + other.w));
		}
		/// @brief Subtracts two Vector4s.
		/// @param[in] other The other Vector4.
		/// @return The resulting Vector4.
		template <typename S>
		inline Vector4<T> operator-(const Vector4<S>& other) const
		{
			return Vector4<T>((T)(this->x - other.x), (T)(this->y - other.y), (T)(this->z - other.z), (T)(this->w - other.w));
		}
		/// @brief Multiplies two Vector4s.
		/// @param[in] other The other Vector4.
		/// @return The resulting Vector4.
		template <typename S>
		inline Vector4<T> operator*(const Vector4<S>& other) const
		{
			return Vector4<T>((T)(this->x * other.x), (T)(this->y * other.y), (T)(this->z * other.z), (T)(this->w * other.w));
		}
		/// @brief Divides two Vector4s.
		/// @param[in] other The other Vector4.
		/// @return The resulting Vector4.
		template <typename S>
		inline Vector4<T> operator/(const Vector4<S>& other) const
		{
			return Vector4<T>((T)(this->x / other.x), (T)(this->y / other.y), (T)(this->z / other.z), (T)(this->w / other.w));
		}
		/// @brief Multiplies Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return The resulting Vector4.
		template <typename S>
		inline Vector4<T> operator*(S factor) const
		{
			return Vector4<T>((T)(this->x * factor), (T)(this->y * factor), (T)(this->z * factor), (T)(this->w * factor));
		}
		/// @brief Divides Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return The resulting Vector4.
		inline Vector4<T> operator/(int factor) const
		{
			return Vector4<T>(this->x / factor, this->y / factor, this->z / factor, (T)(this->w / factor));
		}
		/// @brief Divides Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return The resulting Vector4.
		inline Vector4<T> operator/(float factor) const
		{
			float invertedFactor = 1.0f / factor;
			return Vector4<T>((T)(this->x * invertedFactor), (T)(this->y * invertedFactor), (T)(this->z * invertedFactor), (T)(this->w * invertedFactor));
		}
		/// @brief Divides Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return The resulting Vector4.
		inline Vector4<T> operator/(double factor) const
		{
			double invertedFactor = 1.0 / factor;
			return Vector4<T>((T)(this->x * invertedFactor), (T)(this->y * invertedFactor), (T)(this->z * invertedFactor), (T)(this->w * invertedFactor));
		}
		/// @brief Sets this Vector4 to another one.
		/// @param[in] other The other Vector4.
		/// @return This Vector4.
		template <typename S>
		inline Vector4<T> operator=(const Vector4<S>& other)
		{
			this->x = (T)other.x;
			this->y = (T)other.y;
			this->z = (T)other.z;
			this->w = (T)other.w;
			return (*this);
		}
		/// @brief Sets this Vector4 to a Rectangle.
		/// @param[in] rect Rectangle.
		/// @return This Vector4.
		template <typename S>
		inline Vector4<T> operator=(const Rectangle<S>& rect)
		{
			this->x = (T)rect.x;
			this->y = (T)rect.y;
			this->z = (T)rect.w;
			this->w = (T)rect.h;
			return (*this);
		}
		/// @brief Adds another Vector4 to this one.
		/// @param[in] other The other Vector4.
		/// @return A copy of this Vector4.
		template <typename S>
		inline Vector4<T> operator+=(const Vector4<S>& other)
		{
			this->x = (T)(this->x + other.x);
			this->y = (T)(this->y + other.y);
			this->z = (T)(this->z + other.z);
			this->w = (T)(this->w + other.w);
			return (*this);
		}
		/// @brief Subtracts another Vector4 to this one.
		/// @param[in] other The other Vector4.
		/// @return A copy of this Vector4.
		template <typename S>
		inline Vector4<T> operator-=(const Vector4<S>& other)
		{
			this->x = (T)(this->x - other.x);
			this->y = (T)(this->y - other.y);
			this->z = (T)(this->z - other.z);
			this->w = (T)(this->w - other.w);
			return (*this);
		}
		/// @brief Multiplies this Vector4 with another one.
		/// @param[in] other The other Vector4.
		/// @return A copy of this Vector4.
		template <typename S>
		inline Vector4<T> operator*=(const Vector4<S>& other)
		{
			this->x = (T)(this->x * other.x);
			this->y = (T)(this->y * other.y);
			this->z = (T)(this->z * other.z);
			this->w = (T)(this->w * other.w);
			return (*this);
		}
		/// @brief Divides this Vector4 with another one.
		/// @param[in] other The other Vector4.
		/// @return A copy of this Vector4.
		template <typename S>
		inline Vector4<T> operator/=(const Vector4<S>& other)
		{
			this->x = (T)(this->x / other.x);
			this->y = (T)(this->y / other.y);
			this->z = (T)(this->z / other.z);
			this->w = (T)(this->w / other.w);
			return (*this);
		}
		/// @brief Multiplies this Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return A copy of this Vector4.
		inline Vector4<T> operator*=(int factor)
		{
			this->x *= factor;
			this->y *= factor;
			this->z *= factor;
			this->w *= factor;
			return (*this);
		}
		/// @brief Multiplies this Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return A copy of this Vector4.
		inline Vector4<T> operator*=(float factor)
		{
			this->x = (T)(this->x * factor);
			this->y = (T)(this->y * factor);
			this->z = (T)(this->z * factor);
			this->w = (T)(this->w * factor);
			return (*this);
		}
		/// @brief Multiplies this Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return A copy of this Vector4.
		inline Vector4<T> operator*=(double factor)
		{
			this->x = (T)(this->x * factor);
			this->y = (T)(this->y * factor);
			this->z = (T)(this->z * factor);
			this->w = (T)(this->w * factor);
			return (*this);
		}
		/// @brief Divides this Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return A copy of this Vector4.
		inline Vector4<T> operator/=(int factor)
		{
			this->x /= factor;
			this->y /= factor;
			this->z /= factor;
			this->w /= factor;
			return (*this);
		}
		/// @brief Divides this Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return A copy of this Vector4.
		inline Vector4<T> operator/=(float factor)
		{
			float invertedFactor = 1.0f / factor;
			this->x = (T)(this->x * invertedFactor);
			this->y = (T)(this->y * invertedFactor);
			this->z = (T)(this->z * invertedFactor);
			this->w = (T)(this->w * invertedFactor);
			return (*this);
		}
		/// @brief Divides this Vector4 with a factor.
		/// @param[in] factor The factor.
		/// @return A copy of this Vector4.
		inline Vector4<T> operator/=(double factor)
		{
			double invertedFactor = 1.0 / factor;
			this->x = (T)(this->x * invertedFactor);
			this->y = (T)(this->y * invertedFactor);
			this->z = (T)(this->z * invertedFactor);
			this->w = (T)(this->w * invertedFactor);
			return (*this);
		}
		/// @brief Checks if two Vector4s are equal.
		/// @param[in] other The other Vector4.
		/// @return True if the two Vector4s are equal.
		/// @note Beware of floating point errors.
		inline bool operator==(const Vector4<T>& other) const
		{
			return (this->x == other.x && this->y == other.y && this->z == other.z && this->w == other.w);
		}
		/// @brief Checks if two Vector4s are not equal.
		/// @param[in] other The other Vector4.
		/// @return True if the two Vector4s are not equal.
		/// @note Beware of floating point errors.
		inline bool operator!=(const Vector4<T>& other) const
		{
			return (!(*this == other));
		}
		
	};

}

/// @brief Typedef for simpler code.
typedef gtypes::Vector4<int> gvec4i;
/// @brief Typedef for simpler code.
typedef const gtypes::Vector4<int>& cgvec4i;
/// @brief Typedef for simpler code.
typedef gtypes::Vector4<float> gvec4f;
/// @brief Typedef for simpler code.
typedef const gtypes::Vector4<float>& cgvec4f;
/// @brief Typedef for simpler code.
typedef gtypes::Vector4<double> gvec4d;
/// @brief Typedef for simpler code.
typedef const gtypes::Vector4<double>& cgvec4d;

/// @brief Alias for simpler code.
#define gvec4 gtypes::Vector4

#endif
