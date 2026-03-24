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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_BufferObjectLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_BufferObjectLayer_hpp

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

#include <Kros/Utils/array_view.hpp>

#include "BufferObject.hpp"
#include <Implementation/BufferObjects/BufferObjectTarget.hpp>
#include "BufferObjectTargetName.hpp"

namespace Kros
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
			constexpr BufferObjectTarget GetBufferObjectTargetByParameter(GLenum id);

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

	constexpr BufferObjectTarget BufferObjectLayer::GetBufferObjectTargetByParameter(GLenum id)
	{
		switch (id)
		{
			case GL_ARRAY_BUFFER_BINDING:
			//case GL_ARRAY_BUFFER_SIZE:
			//case GL_MAX_ARRAY_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::Array);
			case GL_ATOMIC_COUNTER_BUFFER_BINDING:
			case GL_ATOMIC_COUNTER_BUFFER_SIZE:
			case GL_MAX_ATOMIC_COUNTER_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::AtomicCounter);
			case GL_COPY_READ_BUFFER_BINDING:
			//case GL_COPY_READ_BUFFER_SIZE:
			//case GL_MAX_COPY_READ_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::CopyRead);
			case GL_COPY_WRITE_BUFFER_BINDING:
			//case GL_COPY_WRITE_BUFFER_SIZE:
			//case GL_MAX_COPY_WRITE_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::CopyWrite);
			case GL_DRAW_INDIRECT_BUFFER_BINDING:
			//case GL_DRAW_INDIRECT_BUFFER_SIZE:
			//case GL_MAX_DRAW_INDIRECT_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::DrawIndirect);
			case GL_DISPATCH_INDIRECT_BUFFER_BINDING:
			//case GL_DISPATCH_INDIRECT_BUFFER_SIZE:
			//case GL_MAX_DISPATCH_INDIRECT_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::DispatchIndirect);
			case GL_ELEMENT_ARRAY_BUFFER_BINDING:
			//case GL_ELEMENT_ARRAY_BUFFER_SIZE:
			//case GL_MAX_ELEMENT_ARRAY_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::ElementArray);
			case GL_PIXEL_PACK_BUFFER_BINDING:
			//case GL_PIXEL_PACK_BUFFER_SIZE:
			//case GL_MAX_PIXEL_PACK_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::PixelPack);
			case GL_PIXEL_UNPACK_BUFFER_BINDING:
			//case GL_PIXEL_UNPACK_BUFFER_SIZE:
			//case GL_MAX_PIXEL_UNPACK_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::PixelUnpack);
			case GL_QUERY_BUFFER_BINDING:
			//case GL_QUERY_BUFFER_SIZE:
			//case GL_MAX_QUERY_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::Query);
			case GL_SHADER_STORAGE_BUFFER_BINDING:
			case GL_SHADER_STORAGE_BUFFER_SIZE:
			case GL_MAX_SHADER_STORAGE_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::ShaderStorage);
			case GL_TEXTURE_BUFFER_BINDING:
			case GL_TEXTURE_BUFFER_SIZE:
			//case GL_MAX_TEXTURE_BUFFER_BINDINGS:
				return GetBufferObjectTarget(TargetName::Texture);
			case GL_TRANSFORM_FEEDBACK_BUFFER_BINDING:
			case GL_TRANSFORM_FEEDBACK_BUFFER_SIZE:
			case GL_MAX_TRANSFORM_FEEDBACK_BUFFERS:
				return GetBufferObjectTarget(TargetName::TransformFeedback);
			case GL_UNIFORM_BUFFER_BINDING:
			case GL_UNIFORM_BUFFER_SIZE:
			case GL_MAX_UNIFORM_BUFFER_BINDINGS:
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
