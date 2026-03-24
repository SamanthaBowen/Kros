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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_PointerObject_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_PointerObject_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	template <typename T = const void *>
	class PointerObject;

	template <>
	class PointerObject<const void *>
	{
		friend class OpenGl::Context;

		public:
			const void *Pointer;

			void GetLabel(GLsizei bufSize, GLsizei *length, char *label);
			void SetLabel(GLsizei length, const char *label);
		protected:
			constexpr PointerObject(const void *ptr) :
				Pointer(ptr)
			{
			}
	};

	template <typename T>
	class PointerObject
	{
		public:
			T Pointer;

			inline void GetLabel(GLsizei bufSize, GLsizei *length, char *label)
			{
				PointerObject<const void *>(*this).GetLabel(bufSize, length, label);
			}

			void SetLabel(GLsizei length, const char *label)
			{
				PointerObject<const void *>(*this).SetLabel(length, label);
			}

			operator PointerObject<const void*>() const
			{
				return PointerObject<const void*>(Pointer);
			}
		protected:
			constexpr PointerObject(T ptr) :
				Pointer(ptr)
			{
			}
	};
}
}
}
}

#endif
