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

#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline TextureLayer *GetTextureLayer()
{
	return Context::GetCurrent()->GetTextureLayer();
}

inline static TextureUnit GetTextureUnitById(GLuint id)
{
	return GetTextureLayer()->GetTextureUnitById(id);
}

inline static Sampler GetSampler(GLuint id)
{
	return GetTextureLayer()->GetSampler(id);
}

extern "C"
{
	void glBindSampler(GLuint unit, GLuint sampler)
	{
		GetTextureUnitById(unit).SetCurrentSampler(GetSampler(sampler));
	}

	void glDeleteSamplers(GLsizei n, const GLuint *samplers)
	{
		GetTextureLayer()->DeleteSamplers(array_view(samplers, n));
	}

	void glGenSamplers(GLsizei n, GLuint *samplers)
	{
		GetTextureLayer()->CreateSamplers(n, as_array(samplers));
	}

	void glSamplerParameterf(GLuint sampler, GLenum pname, GLfloat param)
	{
		GetSampler(sampler).SetParameter(pname, param);
	}

	void glSamplerParameteri(GLuint sampler, GLenum pname, GLint param)
	{
		GetSampler(sampler).SetParameter(pname, param);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBindSampler);
DEFINE_PROCEDURE(glDeleteSamplers);
DEFINE_PROCEDURE(glGenSamplers);
DEFINE_PROCEDURE(glSamplerParameterf);
DEFINE_PROCEDURE(glSamplerParameteri);
