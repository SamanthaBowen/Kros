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
