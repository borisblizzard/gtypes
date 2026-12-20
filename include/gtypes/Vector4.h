/// @file
/// 
/// @copyright This program is free software; you can redistribute it and/or modify it under
/// the terms of the BSD license: http://opensource.org/licenses/BSD-3-Clause

#ifndef GTYPES_VECTOR_4_H
#define GTYPES_VECTOR_4_H

#include <math.h>

#include "gtypes/gtypesExport.h"
#include "gtypes/Rectangle.h"
#include "gtypes/Vector2.h"
#include "gtypes/Vector3.h"

namespace gtypes
{
	/// @brief Represents a 4D vector.
	template <typename T>
	class Vector4
	{
	public:
		/// @brief X coordinate.
		T x = 0;
		/// @brief Y coordinate.
		T y = 0;
		/// @brief Z coordinate.
		T z = 0;
		/// @brief W coordinate.
		T w = 0;

		/// @brief Basic constructor.
		inline Vector4()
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
		/// @param[in] x X coordinate.
		/// @param[in] y Y coordinate.
		/// @param[in] v Vector2.
		inline Vector4(T x, T y, const Vector2<T>& v) :
			Vector4(x, x, v.x, v.y)
		{
		}
		/// @brief Constructor.
		/// @param[in] v Vector3.
		/// @param[in] w W coordinate.
		inline Vector4(const Vector3<T>& v, T w) :
			Vector4(v.x, v.y, v.z, w)
		{
		}
		/// @brief Constructor.
		/// @param[in] x X coordinate.
		/// @param[in] v Vector3.
		inline Vector4(T x, const Vector3<T>& v) :
			Vector4(x, v.x, v.y, v.z)
		{
		}
		/// @brief Constructor.
		/// @param[in] v Vector2.
		/// @param[in] z Z coordinate.
		/// @param[in] w W coordinate.
		inline Vector4(const Vector2<T>& v, T z, T w) :
			Vector4(v.x, v.y, z, w)
		{
		}
		/// @brief Constructor.
		/// @param[in] v0 Vector2.
		/// @param[in] v1 Vector2.
		inline Vector4(const Vector2<T>& v0, const Vector2<T>& v1) :
			Vector4(v0.x, v0.y, v1.x, v1.y)
		{
		}
		/// @brief Constructor.
		/// @param[in] rect Rectangle.
		inline Vector4(const Rectangle<T>& rect) :
			Vector4(rect.x, rect.y, rect.w, rect.h)
		{
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] x X coordinate.
		/// @param[in] y Y coordinate.
		inline void set(T x, T y)
		{
			this->x = x;
			this->y = y;
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] x X coordinate.
		/// @param[in] y Y coordinate.
		/// @param[in] z Z coordinate.
		inline void set(T x, T y, T z)
		{
			this->x = x;
			this->y = y;
			this->z = z;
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
		/// @param[in] x X coordinate.
		/// @param[in] y Y coordinate.
		/// @param[in] v Vector2.
		inline void set(T x, T y, const Vector2<T>& v)
		{
			this->x = x;
			this->y = y;
			this->z = v.x;
			this->w = v.y;
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] v Vector3.
		inline void set(const Vector3<T>& v)
		{
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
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
		/// @param[in] x X coordinate.
		/// @param[in] v Vector3.
		inline void set(T x, const Vector3<T>& v)
		{
			this->x = x;
			this->y = v.x;
			this->z = v.y;
			this->w = v.z;
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] v Vector2.
		inline void set(const Vector2<T>& v)
		{
			this->x = v.x;
			this->y = v.y;
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] v Vector2.
		/// @param[in] z Z coordinate.
		inline void set(const Vector2<T>& v, T z)
		{
			this->x = v.x;
			this->y = v.y;
			this->z = z;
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
		/// @brief Sets the values of the Vector4.
		/// @param[in] v0 Vector2.
		/// @param[in] v1 Vector2.
		inline void set(const Vector2<T>& v0, const Vector2<T>& v1)
		{
			this->x = v0.x;
			this->y = v0.y;
			this->z = v1.x;
			this->w = v1.y;
		}
		/// @brief Sets the values of the Vector4.
		/// @param[in] rect Rectangle.
		inline void set(const Rectangle<T>& rect)
		{
			this->x = rect.x;
			this->y = rect.y;
			this->z = rect.w;
			this->w = rect.h;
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
		/// @brief Calculates the dot-product between this and another Vector4.
		/// @param[in] other The other Vector4.
		/// @return The dot-product.
		inline T dot(const Vector4<T>& other) const
		{
			return (this->x * other.x + this->y * other.y + this->z * other.z + this->w * other.w);
		}
		/// @brief Finds the intersection between two lines in space. The Vector4 is treated as a (x1,y1) -> (x2,y2) vector with z and w being x2 and y2 respectively.
		/// @param[in] other The other Vector4.
		/// @param[out] result The resulting Vector2.
		/// @return True if an intersection was found.
		inline bool lineIntersection(const Vector4<T>& other, Vector2<float>& result) const
		{
			float A2 = (float)(other.w - other.y);
			float B2 = (float)(other.z - other.x);
			float C2 = (float)(A2 * other.x + B2 * other.y);
			float A1 = (float)(this->w - this->y);
			float B1 = (float)(this->z - this->x);
			float C1 = (float)(A1 * this->x + B1 * this->y);
			float det = A1 * B2 - A2 * B1;
			if (det == 0.0f)
			{
				return false;
			}
			float invDet = 1.0f / det;
			result.set((B2 * C1 - B1 * C2) * invDet, -(A1 * C2 - A2 * C1) * invDet);
			return true;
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
