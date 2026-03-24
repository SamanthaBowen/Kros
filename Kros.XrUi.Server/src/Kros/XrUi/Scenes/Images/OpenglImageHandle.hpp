/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Scenes_OpenglImageHandle_hpp
#define Kros_XrUi_Scenes_OpenglImageHandle_hpp

#include <GL/glcorearb.h>

#include "ImageHandle.hpp"

namespace Kros::XrUi::Scenes
{
	class OpenglImageHandle :
		public ImageHandle
	{
		public:
			OpenglImageHandle() = default;
			OpenglImageHandle(std::nullptr_t other);
			explicit OpenglImageHandle(ImageHandle other);

			OpenglImageHandle& operator =(std::nullptr_t rhs);

			GLuint GetId() const;
			GLenum GetTarget() const;
	};

	inline OpenglImageHandle::OpenglImageHandle(std::nullptr_t other) :
		OpenglImageHandle()
	{
	}

	inline OpenglImageHandle& OpenglImageHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}
}

#endif
