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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_Get_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_Get_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
namespace Originals
{
	namespace gl_core
	{
		// Get
		DECLARE_ORIGINAL_GL(GetBooleanv);
		DECLARE_ORIGINAL_GL(GetDoublev);
		DECLARE_ORIGINAL_GL(GetFloatv);
		DECLARE_ORIGINAL_GL(GetIntegerv);
		DECLARE_ORIGINAL_GL(GetInteger64v);
		DECLARE_ORIGINAL_GL(GetPointerv);
		DECLARE_ORIGINAL_GL(GetString);
		DECLARE_ORIGINAL_GL(GetBooleani_v);
		DECLARE_ORIGINAL_GL(GetDoublei_v);
		DECLARE_ORIGINAL_GL(GetFloati_v);
		DECLARE_ORIGINAL_GL(GetIntegeri_v);
		DECLARE_ORIGINAL_GL(GetInteger64i_v);
		DECLARE_ORIGINAL_GL(GetStringi);
	}
}
}
}
}
}
}

#endif
