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

#ifndef Kros_Aux_Graphics_OpenGl_detail_Libraries
#define Kros_Aux_Graphics_OpenGl_detail_Libraries

#include <dlfcn.h>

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
	extern void *const GlLibrary;
	extern void *const GlxLibrary;

	template <typename Func>
	static Func *GetOriginal(void *library, const char *name)
	{
		return (Func *)(dlsym(library, name));
	}

	template <typename Func>
	static Func *GetOriginalGl(const char *name)
	{
		return (Func *)(dlsym(GlLibrary, name));
	}

	template <typename Func>
	static Func *GetOriginalGlx(const char *name)
	{
		return (Func *)(dlsym(GlxLibrary, name));
	}
}
}
}
}
}
}

#endif
