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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_TransformFeedbackLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_TransformFeedbackLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Kros/Utils/array_view.hpp>

#include "TransformFeedback.hpp"
#include "TransformFeedbackTarget.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class TransformFeedbackLayer
	{
		friend class OpenGl::Context;

		public:
			constexpr TransformFeedback GetTransformFeedback(GLuint id)
			{
				// TODO: Check if valid?
				return TransformFeedback(id);
			}

			constexpr TransformFeedbackTarget GetTransformFeedbackTarget(GLenum name)
			{
				// TODO: Check if valid?
				return TransformFeedbackTarget(name);
			}

			// TODO: constexpr MainTransformFeedbackTarget GetTransformFeedbackTarget();
			// TODO: BufferObjectTarget MainTransformFeedbackTarget.BufferTarget

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(Utils::array_view<GLuint> transformFeedbacks);
			// TODO: bool IsValidTransformFeedback(GLsizei id);

			void Begin(GLenum primitiveMode);
			void End();
			void Pause();
			void Resume();
		private:
			TransformFeedbackLayer() = default;
	};
}
}
}
}

#endif
