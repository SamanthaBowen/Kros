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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_BufferObjectTarget_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_BufferObjectTarget_hpp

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

#include "BufferObject.hpp"
#include "BufferObjectTargetName.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class BufferObjectLayer;

	class BufferObjectTarget
	{
		friend class OpenGl::BufferObjectLayer;

		public:
			using TargetName = BufferObjectTargetName;

			const TargetName Name;

			BufferObject GetCurrent();
			GLint64 GetRangeSize();
			GLint GetMaxBindings();

			void Bind(BufferObject bufferObject);
			void BindBase(GLuint index, BufferObject bufferObject);
			void BindRange(GLuint index, BufferObject bufferObject, GLintptr offset, GLsizeiptr size);

			void GetPointer(GLenum pname, GLvoid *(&params)[]);

			void Data(GLsizeiptr size, const GLvoid *data, GLenum usage);
			void Subdata(GLintptr offset, GLsizeiptr size, const GLvoid *data);

			void CopySubdata(BufferObjectTarget dest, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size);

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
			GLenum mRangeSizeName;
			GLenum mMaxBindingsName;

			static constexpr GLenum GetBindingName(TargetName name)
			{
				switch (name)
				{
					case TargetName::Array:
						return GL_ARRAY_BUFFER_BINDING;
					case TargetName::AtomicCounter:
						return GL_ATOMIC_COUNTER_BUFFER_BINDING;
					case TargetName::CopyRead:
						return GL_COPY_READ_BUFFER_BINDING;
					case TargetName::CopyWrite:
						return GL_COPY_WRITE_BUFFER_BINDING;
					case TargetName::DrawIndirect:
						return GL_DRAW_INDIRECT_BUFFER_BINDING;
					case TargetName::DispatchIndirect:
						return GL_DISPATCH_INDIRECT_BUFFER_BINDING;
					case TargetName::ElementArray:
						return GL_ELEMENT_ARRAY_BUFFER_BINDING;
					case TargetName::PixelPack:
						return GL_PIXEL_PACK_BUFFER_BINDING;
					case TargetName::PixelUnpack:
						return GL_PIXEL_UNPACK_BUFFER_BINDING;
					case TargetName::Query:
						return GL_QUERY_BUFFER_BINDING;
					case TargetName::ShaderStorage:
						return GL_SHADER_STORAGE_BUFFER_BINDING;
					case TargetName::Texture:
						return GL_TEXTURE_BUFFER_BINDING;
					case TargetName::TransformFeedback:
						return GL_TRANSFORM_FEEDBACK_BUFFER_BINDING;
					case TargetName::Uniform:
						return GL_UNIFORM_BUFFER_BINDING;
				}

				// TODO: Error?
				return 0;
			}

			static constexpr GLenum GetRangeSizeName(TargetName name)
			{
				switch (name)
				{
					case TargetName::Array:
						return 0; //return GL_ARRAY_BUFFER_SIZE;
					case TargetName::AtomicCounter:
						return GL_ATOMIC_COUNTER_BUFFER_SIZE;
					case TargetName::CopyRead:
						return 0; //return GL_COPY_READ_BUFFER_SIZE;
					case TargetName::CopyWrite:
						return 0; //return GL_COPY_WRITE_BUFFER_SIZE;
					case TargetName::DrawIndirect:
						return 0; //return GL_DRAW_INDIRECT_BUFFER_SIZE;
					case TargetName::DispatchIndirect:
						return 0; //return GL_DISPATCH_INDIRECT_BUFFER_SIZE;
					case TargetName::ElementArray:
						return 0; //return GL_ELEMENT_ARRAY_BUFFER_SIZE;
					case TargetName::PixelPack:
						return 0; //return GL_PIXEL_PACK_BUFFER_SIZE;
					case TargetName::PixelUnpack:
						return 0; //return GL_PIXEL_UNPACK_BUFFER_SIZE;
					case TargetName::Query:
						return 0; //return GL_QUERY_BUFFER_SIZE;
					case TargetName::ShaderStorage:
						return GL_SHADER_STORAGE_BUFFER_SIZE;
					case TargetName::Texture:
						return GL_TEXTURE_BUFFER_SIZE;
					case TargetName::TransformFeedback:
						return GL_TRANSFORM_FEEDBACK_BUFFER_SIZE;
					case TargetName::Uniform:
						return GL_UNIFORM_BUFFER_SIZE;
				}

				// TODO: Error?
				return 0;
			}

			static constexpr GLenum GetMaxBindingsName(TargetName name)
			{
				switch (name)
				{
					case TargetName::Array:
						return 0; //return GL_MAX_ARRAY_BUFFER_BINDINGS;
					case TargetName::AtomicCounter:
						return GL_MAX_ATOMIC_COUNTER_BUFFER_BINDINGS;
					case TargetName::CopyRead:
						return 0; //return GL_MAX_COPY_READ_BUFFER_BINDINGS;
					case TargetName::CopyWrite:
						return 0; //return GL_MAX_COPY_RIGHT_BUFFER_BINDINGS;
					case TargetName::DrawIndirect:
						return 0; //return GL_MAX_DRAW_INDIRECT_BUFFER_BINDINGS;
					case TargetName::DispatchIndirect:
						return 0; //return GL_MAX_DISPATCH_INDIRECT_BUFFER_BINDINGS;
					case TargetName::ElementArray:
						return 0; //return GL_MAX_ELEMENT_ARRAY_BUFFER_BINDINGS;
					case TargetName::PixelPack:
						return 0; //return GL_MAX_PIXEL_PACK_BUFFER_BINDINGS;
					case TargetName::PixelUnpack:
						return 0; //return GL_MAX_PIXEL_UNPACK_BUFFER_BINDINGS;
					case TargetName::Query:
						return 0; //return GL_MAX_QUERY_BUFFER_BINDINGS;
					case TargetName::ShaderStorage:
						return GL_MAX_SHADER_STORAGE_BUFFER_BINDINGS;
					case TargetName::Texture:
						return 0; //return GL_MAX_TEXTURE_BUFFER_BINDINGS;
					case TargetName::TransformFeedback:
						return GL_MAX_TRANSFORM_FEEDBACK_BUFFERS;
					case TargetName::Uniform:
						return GL_MAX_UNIFORM_BUFFER_BINDINGS;
				}

				// TODO: Error?
				return 0;
			}

			constexpr BufferObjectTarget(TargetName name) :
				Name(name),
				mBindingName(GetBindingName(name)),
				mRangeSizeName(GetRangeSizeName(name)),
				mMaxBindingsName(GetMaxBindingsName(name))
			{
			}
	};
}
}
}
}

#endif
