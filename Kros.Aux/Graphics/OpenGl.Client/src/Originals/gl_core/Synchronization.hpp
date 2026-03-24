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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_Synchronization_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_Synchronization_hpp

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
		// General Synchronization
		DECLARE_ORIGINAL_GL(Finish);
		DECLARE_ORIGINAL_GL(Flush);

		// Sync Objects
		DECLARE_ORIGINAL_GL(ClientWaitSync);
		DECLARE_ORIGINAL_GL(DeleteSync);
		DECLARE_ORIGINAL_GL(FenceSync);
		DECLARE_ORIGINAL_GL(GetSynciv);
		DECLARE_ORIGINAL_GL(WaitSync);
	}
}
}
}
}
}
}

#endif
