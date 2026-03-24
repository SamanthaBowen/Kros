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

#ifndef Kros_Aux_Graphics_OpenGl_detail_ArbObjectRef_hpp
#define Kros_Aux_Graphics_OpenGl_detail_ArbObjectRef_hpp

#include <stdexcept>

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

#include "Implementation/Context.hpp"
#include "Implementation/Convert.hpp"
#include "Implementation/Shaders/Program.hpp"
#include "Implementation/Shaders/Shader.hpp"

#include <Shim/gl_arb/30_shader_objects/ArbObjectManager.hpp>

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
	class ArbObjectRef
	{
		friend class detail::ArbObjectManager;

		public:
			const GLhandleARB Handle;

			constexpr ArbObjectRef(std::nullptr_t np);

			template <typename T>
			void GetParameter(GLenum pname, T &param);

			GLenum GetObjectType();

			inline bool GetIsProgram()
			{
				return (GetObjectType() == GL_PROGRAM_OBJECT_ARB);
			}

			inline bool GetIsShader()
			{
				return (GetObjectType() == GL_SHADER_OBJECT_ARB);
			}

			Program AsProgram();
			Shader AsShader();
		private:
			const ArbObjectManager::ArbObjectData *const mData;

			ArbObjectRef(GLhandleARB handle, const ArbObjectManager::ArbObjectData *data) :
				Handle(handle),
				mData(data)
			{
			}
	};

	constexpr ArbObjectRef::ArbObjectRef(std::nullptr_t np) :
		Handle(0),
		mData(np)
	{
	}

	template <typename T>
	void ArbObjectRef::GetParameter(GLenum pname, T &param)
	{
		switch (pname)
		{
			case GL_OBJECT_TYPE_ARB:
				Convert(GetObjectType(), param);
				break;
			case GL_OBJECT_SUBTYPE_ARB:
				throw std::logic_error("Not Implemented GL_OBJECT_SUBTYPE_ARB");
			case GL_OBJECT_DELETE_STATUS_ARB:
				throw std::logic_error("Not Implemented GL_OBJECT_DELETE_STATUS_ARB");
			case GL_OBJECT_LINK_STATUS_ARB:
			{
				GLint result;
				AsProgram().GetParameter(GL_LINK_STATUS, result);
				Convert(result, param);
				break;
			}
			case GL_OBJECT_VALIDATE_STATUS_ARB:
			{
				GLint result;
				AsProgram().GetParameter(GL_VALIDATE_STATUS, result);
				Convert(result, param);
				break;
			}
			case GL_OBJECT_COMPILE_STATUS_ARB:
			{
				GLint result;
				AsShader().GetParameter(GL_COMPILE_STATUS, result);
				Convert(result, param);
				break;
			}
			case GL_OBJECT_INFO_LOG_LENGTH_ARB:
				Convert(0, param);
				break;
			case GL_OBJECT_ATTACHED_OBJECTS_ARB:
			{
				GLint result;
				AsProgram().GetParameter(GL_ATTACHED_SHADERS, result);
				Convert(result, param);
				break;
			}
			case GL_OBJECT_ACTIVE_UNIFORMS_ARB:
			{
				GLint result;
				AsProgram().GetParameter(GL_ACTIVE_UNIFORMS, result);
				Convert(result, param);
				break;
			}
			case GL_OBJECT_ACTIVE_UNIFORM_MAX_LENGTH_ARB:
			{
				GLint result;
				AsProgram().GetParameter(GL_ACTIVE_UNIFORM_MAX_LENGTH, result);
				Convert(result, param);
				break;
			}
			case GL_OBJECT_SHADER_SOURCE_LENGTH_ARB:
			{
				GLint result;
				AsShader().GetParameter(GL_SHADER_SOURCE_LENGTH, result);
				Convert(result, param);
				break;
			}
		}
	}

	inline GLenum ArbObjectRef::GetObjectType()
	{
		return mData->Type;
	}

	inline Program ArbObjectRef::AsProgram()
	{
		return Context::GetCurrent()->GetShaderLayer()->GetProgram(mData->VanillaId);
	}

	inline Shader ArbObjectRef::AsShader()
	{
		return Context::GetCurrent()->GetShaderLayer()->GetShader(mData->VanillaId);
	}
}
}
}
}
}

#endif
