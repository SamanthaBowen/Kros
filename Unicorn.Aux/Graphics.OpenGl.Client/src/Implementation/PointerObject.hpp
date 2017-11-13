#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_PointerObject_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_PointerObject_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
	class Context;

	template <typename T = const void *>
	class PointerObject;

	template <>
	class PointerObject<const void *>
	{
		friend class detail::Context;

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
}

#endif
