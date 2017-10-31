#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include <Unicorn/Utils/array_view.hpp>

#include "BufferObjectRef.hpp"
#include "BufferObjectTargetRef.hpp"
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
	class Context;
	class BufferObjectRef;

	class BufferObjectLayer
	{
		friend class detail::Context;

		public:
			using TargetName = BufferObjectTargetName;

			constexpr BufferObjectRef GetBufferObject(GLuint id)
			{
				// TODO: Check if valid?
				return BufferObjectRef(id);
			}

			constexpr BufferObjectTargetRef GetBufferObjectTarget(TargetName id);
			constexpr BufferObjectTargetRef GetBufferObjectTargetByBindingName(GLenum id);

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(const Utils::array_view<GLuint> &bufferObjects);
			// TODO: bool IsValidBufferObject(GLsizei id);
		private:
			BufferObjectLayer() = default;
	};

	constexpr BufferObjectTargetRef BufferObjectLayer::GetBufferObjectTarget(TargetName id)
	{
		switch (id)
		{
			case TargetName::Array:
				return BufferObjectTargetRef(TargetName::Array, GL_ARRAY_BUFFER_BINDING);
			case TargetName::AtomicCounter:
				return BufferObjectTargetRef(TargetName::AtomicCounter, GL_ATOMIC_COUNTER_BUFFER_BINDING);
			case TargetName::CopyRead:
				return BufferObjectTargetRef(TargetName::CopyRead, GL_COPY_READ_BUFFER_BINDING);
			case TargetName::CopyWrite:
				return BufferObjectTargetRef(TargetName::CopyWrite, GL_COPY_WRITE_BUFFER_BINDING);
			case TargetName::DrawIndirect:
				return BufferObjectTargetRef(TargetName::DrawIndirect, GL_DRAW_INDIRECT_BUFFER_BINDING);
			case TargetName::DispatchIndirect:
				return BufferObjectTargetRef(TargetName::DispatchIndirect, GL_DISPATCH_INDIRECT_BUFFER_BINDING);
			case TargetName::ElementArray:
				return BufferObjectTargetRef(TargetName::ElementArray, GL_ELEMENT_ARRAY_BUFFER_BINDING);
			case TargetName::PixelPack:
				return BufferObjectTargetRef(TargetName::PixelPack, GL_PIXEL_PACK_BUFFER_BINDING);
			case TargetName::PixelUnpack:
				return BufferObjectTargetRef(TargetName::PixelUnpack, GL_PIXEL_UNPACK_BUFFER_BINDING);
			case TargetName::Query:
				return BufferObjectTargetRef(TargetName::Query, GL_QUERY_BUFFER_BINDING);
			case TargetName::ShaderStorage:
				return BufferObjectTargetRef(TargetName::ShaderStorage, GL_SHADER_STORAGE_BUFFER_BINDING);
			case TargetName::Texture:
				return BufferObjectTargetRef(TargetName::Texture, GL_TEXTURE_BUFFER_BINDING);
			case TargetName::TransformFeedback:
				return BufferObjectTargetRef(TargetName::TransformFeedback, GL_TRANSFORM_FEEDBACK_BUFFER_BINDING);
			case TargetName::Uniform:
				return BufferObjectTargetRef(TargetName::Uniform, GL_UNIFORM_BUFFER_BINDING);
		}

		// TODO: Check if valid?
		return BufferObjectTargetRef(id, 0);
	}

	constexpr BufferObjectTargetRef BufferObjectLayer::GetBufferObjectTargetByBindingName(GLenum id)
	{
		switch (id)
		{
			case GL_ARRAY_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::Array);
			case GL_ATOMIC_COUNTER_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::AtomicCounter);
			case GL_COPY_READ_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::CopyRead);
			case GL_COPY_WRITE_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::CopyWrite);
			case GL_DRAW_INDIRECT_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::DrawIndirect);
			case GL_DISPATCH_INDIRECT_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::DispatchIndirect);
			case GL_ELEMENT_ARRAY_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::ElementArray);
			case GL_PIXEL_PACK_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::PixelPack);
			case GL_PIXEL_UNPACK_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::PixelUnpack);
			case GL_QUERY_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::Query);
			case GL_SHADER_STORAGE_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::ShaderStorage);
			case GL_TEXTURE_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::Texture);
			case GL_TRANSFORM_FEEDBACK_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::TransformFeedback);
			case GL_UNIFORM_BUFFER_BINDING:
				return GetBufferObjectTarget(TargetName::Uniform);
		}

		// TODO: Error?
		return BufferObjectTargetRef(TargetName(0), id);
	}
}
}
}
}
}

#endif
