/// @file
/// 
/// @copyright This program is free software; you can redistribute it and/or modify it under
/// the terms of the BSD license: http://opensource.org/licenses/BSD-3-Clause

#include "gtypes/CatmullRomSpline2.h" // has to be here, otherwise the optimizer strips away this class
#include "gtypes/CatmullRomSpline3.h" // has to be here, otherwise the optimizer strips away this class
#include "gtypes/Matrix3.h"
#include "gtypes/Matrix4.h"

namespace gtypes
{
	Matrix3::Matrix3(const Matrix4& mat4)
	{
		this->set(mat4);
	}

	void Matrix3::set(const Matrix4& mat4)
	{
		const int rowSize = sizeof(float) * 3;
		memcpy(this->data, mat4.data, rowSize);
		memcpy(&this->data[3], &mat4.data[4], rowSize);
		memcpy(&this->data[6], &mat4.data[8], rowSize);
	}

	void Matrix3::setTransform(const Matrix4& mat4)
	{
		const int rowSize = sizeof(float) * 2;
		memcpy(this->data, mat4.data, rowSize);
		memcpy(&this->data[3], &mat4.data[4], rowSize);
		memcpy(&this->data[6], &mat4.data[12], rowSize);
		this->data[2] = mat4.data[3];
		this->data[5] = mat4.data[7];
		this->data[8] = mat4.data[15];
	}

}

