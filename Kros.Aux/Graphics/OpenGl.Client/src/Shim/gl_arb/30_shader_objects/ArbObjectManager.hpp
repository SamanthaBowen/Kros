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

#ifndef Kros_Aux_Graphics_OpenGl_detail_ArbObjectManager_hpp
#define Kros_Aux_Graphics_OpenGl_detail_ArbObjectManager_hpp

#include <vector>

#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>

#include "Implementation/Shaders/Program.hpp"
#include "Implementation/Shaders/Shader.hpp"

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
	class ArbObjectRef;

	class ArbObjectManager
	{
		friend ArbObjectRef;

		public:
			static ArbObjectManager Instance;

			ArbObjectRef GetObject(GLhandleARB handle);
			Program GetProgram(GLhandleARB handle);
			ArbObjectRef FindObject(Program program);
			ArbObjectRef FindObject(Shader shader);
			ArbObjectRef CreateProgram();
			ArbObjectRef CreateShader(GLenum shaderType);
			void DeleteObject(ArbObjectRef object);
		private:
			struct ArbObjectData
			{
				GLuint VanillaId;
				GLenum Type;

				constexpr ArbObjectData() :
					VanillaId(0),
					Type(0)
				{
				}

				constexpr ArbObjectData(std::nullptr_t np) :
					ArbObjectData()
				{
				}

				ArbObjectData(GLuint vanillaId, GLenum type) :
					VanillaId(vanillaId),
					Type(type)
				{
				}
			};

			std::vector<ArbObjectData> mObjects;
			size_t mNextIndex;

			ArbObjectManager();

			size_t FreeIndex();
	};
}
}
}
}
}

#include <Shim/gl_arb/30_shader_objects/ArbObjectRef.hpp>

#endif
