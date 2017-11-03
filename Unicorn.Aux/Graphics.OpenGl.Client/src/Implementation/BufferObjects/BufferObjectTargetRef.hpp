#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectTargetRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectTargetRef_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include "BufferObjectRef.hpp"
#include "BufferObjectTargetName.hpp"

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
	class BufferObjectLayer;

	class BufferObjectTargetRef
	{
		friend class detail::BufferObjectLayer;

		public:
			const GLenum Name;

			BufferObjectRef GetCurrent();

			void Bind(BufferObjectRef bufferObject);
			void BindBase(GLuint index, BufferObjectRef bufferObject);
			void BindRange(GLuint index, BufferObjectRef bufferObject, GLintptr offset, GLsizeiptr size);

			void GetPointer(GLenum pname, GLvoid *(&params)[]);

			void Data(GLsizeiptr size, const GLvoid *data, GLenum usage);
			void Subdata(GLintptr offset, GLsizeiptr size, const GLvoid *data);

			void SetStorage(GLsizeiptr size, const void *data, GLbitfield flags);

			void *Map(GLenum access);
			void *MapRange(GLintptr offset, GLsizeiptr length, GLbitfield access);
			bool Unmap();

			void FlushMappedRange(GLintptr offset, GLsizeiptr length);

			/* TODO: .
				Bind (multiple) Base
				Bind (multiple) Range
				Storage
				ClearData
				ClearBufferSubData
				CopySubData
				GetParameter
				GetPointer
				GetSubData
				InvalidateData
				InvalidateSubData
			*/
		private:
			GLenum mBindingName;

			constexpr BufferObjectTargetRef(BufferObjectTargetName id, GLenum bindingName) :
				Name(GLenum(id)),
				mBindingName(bindingName)
			{
			}
	};
}
}
}
}
}

#endif
