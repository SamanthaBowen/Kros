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

#include "BufferObject.hpp"
#include <Implementation/BufferObjects/BufferObjectTarget.hpp>
#include "BufferObjectTargetName.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class BufferObjectLayer
	{
		friend class OpenGl::Context;

		public:
			using TargetName = BufferObjectTargetName;

			constexpr BufferObject GetBufferObject(GLuint id)
			{
				// TODO: Check if valid?
				return BufferObject(id);
			}

			constexpr BufferObjectTarget GetBufferObjectTarget(TargetName id);
			constexpr BufferObjectTarget GetBufferObjectTargetByBindingName(GLenum id);

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(const Utils::array_view<GLuint> &bufferObjects);
			// TODO: bool IsValidBufferObject(GLsizei id);
		private:
			BufferObjectLayer() = default;
	};

	constexpr BufferObjectTarget BufferObjectLayer::GetBufferObjectTarget(TargetName id)
	{
		switch (id)
		{
			case TargetName::Array:
				return BufferObjectTarget(TargetName::Array, GL_ARRAY_BUFFER_BINDING);
			case TargetName::AtomicCounter:
				return BufferObjectTarget(TargetName::AtomicCounter, GL_ATOMIC_COUNTER_BUFFER_BINDING);
			case TargetName::CopyRead:
				return BufferObjectTarget(TargetName::CopyRead, GL_COPY_READ_BUFFER_BINDING);
			case TargetName::CopyWrite:
				return BufferObjectTarget(TargetName::CopyWrite, GL_COPY_WRITE_BUFFER_BINDING);
			case TargetName::DrawIndirect:
				return BufferObjectTarget(TargetName::DrawIndirect, GL_DRAW_INDIRECT_BUFFER_BINDING);
			case TargetName::DispatchIndirect:
				return BufferObjectTarget(TargetName::DispatchIndirect, GL_DISPATCH_INDIRECT_BUFFER_BINDING);
			case TargetName::ElementArray:
				return BufferObjectTarget(TargetName::ElementArray, GL_ELEMENT_ARRAY_BUFFER_BINDING);
			case TargetName::PixelPack:
				return BufferObjectTarget(TargetName::PixelPack, GL_PIXEL_PACK_BUFFER_BINDING);
			case TargetName::PixelUnpack:
				return BufferObjectTarget(TargetName::PixelUnpack, GL_PIXEL_UNPACK_BUFFER_BINDING);
			case TargetName::Query:
				return BufferObjectTarget(TargetName::Query, GL_QUERY_BUFFER_BINDING);
			case TargetName::ShaderStorage:
				return BufferObjectTarget(TargetName::ShaderStorage, GL_SHADER_STORAGE_BUFFER_BINDING);
			case TargetName::Texture:
				return BufferObjectTarget(TargetName::Texture, GL_TEXTURE_BUFFER_BINDING);
			case TargetName::TransformFeedback:
				return BufferObjectTarget(TargetName::TransformFeedback, GL_TRANSFORM_FEEDBACK_BUFFER_BINDING);
			case TargetName::Uniform:
				return BufferObjectTarget(TargetName::Uniform, GL_UNIFORM_BUFFER_BINDING);
		}

		// TODO: Check if valid?
		return BufferObjectTarget(id, 0);
	}

	constexpr BufferObjectTarget BufferObjectLayer::GetBufferObjectTargetByBindingName(GLenum id)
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
		return BufferObjectTarget(TargetName(0), id);
	}
}
}
}
}

#endif
