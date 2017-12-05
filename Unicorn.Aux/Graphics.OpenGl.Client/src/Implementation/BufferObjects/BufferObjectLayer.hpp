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
			constexpr BufferObjectTarget GetBufferObjectTargetByRangeSizeName(GLenum id);

			GLint GetMaxAtomicCounterBufferSize();
			GLint GetMaxTextureBufferTexelCount();

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(const Utils::array_view<GLuint> &bufferObjects);
			// TODO: bool IsValidBufferObject(GLsizei id);
		private:
			BufferObjectLayer() = default;
	};

	constexpr BufferObjectTarget BufferObjectLayer::GetBufferObjectTarget(TargetName name)
	{
		// TODO: Check if valid?
		return BufferObjectTarget(name);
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
		return BufferObjectTarget(TargetName(0));
	}

	constexpr BufferObjectTarget BufferObjectLayer::GetBufferObjectTargetByRangeSizeName(GLenum id)
	{
		switch (id)
		{
			//case GL_ARRAY_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::Array);
			case GL_ATOMIC_COUNTER_BUFFER_SIZE:
				return GetBufferObjectTarget(TargetName::AtomicCounter);
			//case GL_COPY_READ_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::CopyRead);
			//case GL_COPY_WRITE_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::CopyWrite);
			//case GL_DRAW_INDIRECT_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::DrawIndirect);
			//case GL_DISPATCH_INDIRECT_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::DispatchIndirect);
			//case GL_ELEMENT_ARRAY_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::ElementArray);
			//case GL_PIXEL_PACK_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::PixelPack);
			//case GL_PIXEL_UNPACK_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::PixelUnpack);
			//case GL_QUERY_BUFFER_SIZE:
			//	return GetBufferObjectTarget(TargetName::Query);
			case GL_SHADER_STORAGE_BUFFER_SIZE:
				return GetBufferObjectTarget(TargetName::ShaderStorage);
			case GL_TEXTURE_BUFFER_SIZE:
				return GetBufferObjectTarget(TargetName::Texture);
			case GL_TRANSFORM_FEEDBACK_BUFFER_SIZE:
				return GetBufferObjectTarget(TargetName::TransformFeedback);
			case GL_UNIFORM_BUFFER_SIZE:
				return GetBufferObjectTarget(TargetName::Uniform);
		}

		// TODO: Error?
		return BufferObjectTarget(TargetName(0));
	}
}
}
}
}

#endif
