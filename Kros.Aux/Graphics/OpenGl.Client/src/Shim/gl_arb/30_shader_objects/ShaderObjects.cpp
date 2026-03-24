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

#include <iostream>
#include <limits>
#include <stdexcept>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

#include <Shim/gl_arb/30_shader_objects/ArbObjectManager.hpp>
#include <Shim/gl_arb/30_shader_objects/ArbObjectRef.hpp>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

static auto GetArbObject(GLhandleARB handle)
{
	return ArbObjectManager::Instance.GetObject(handle);
}

static auto GetArbProgram(GLhandleARB handle)
{
	return ArbObjectManager::Instance.GetProgram(handle);
}

extern "C"
{
	void glDeleteObjectARB(GLhandleARB obj)
	{
		ArbObjectManager::Instance.DeleteObject(GetArbObject(obj));
	}

	GLhandleARB glGetHandleARB(GLenum pname)
	{
		if (pname == GL_PROGRAM_OBJECT_ARB)
			return ArbObjectManager::Instance.FindObject(GetContext()->GetShaderLayer()->GetCurrentProgram()).Handle;
		else
		{
			// TODO: Allow extensions to hook.
			return 0;
		}
	}

	void glDetachObjectARB(GLhandleARB containerObj, GLhandleARB attachedObj)
	{
		auto container = GetArbObject(containerObj);
		auto attached = GetArbObject(attachedObj);

		if (container.GetIsProgram() && attached.GetIsShader())
			container.AsProgram().DetachShader(attached.AsShader());
		else
			GetContext()->PushError(GL_INVALID_OPERATION);
	}

	GLhandleARB glCreateShaderObjectARB(GLenum shaderType)
	{
		return ArbObjectManager::Instance.CreateShader(shaderType).Handle;
	}

	void glShaderSourceARB(GLhandleARB shaderObj, GLsizei count, const GLchar **string, const GLint *length)
	{
		glShaderSource(GetArbObject(shaderObj).AsShader().Id, count, string, length);
	}

	void glCompileShaderARB(GLhandleARB shaderObj)
	{
		GetArbObject(shaderObj).AsShader().Compile();
	}

	GLhandleARB glCreateProgramObjectARB()
	{
		return ArbObjectManager::Instance.CreateProgram().Handle;
	}

	void glAttachObjectARB(GLhandleARB containerObj, GLhandleARB obj)
	{
		auto container = GetArbObject(containerObj);
		auto object = GetArbObject(obj);

		if (container.GetIsProgram() && object.GetIsShader())
			container.AsProgram().AttachShader(object.AsShader());
		else
			GetContext()->PushError(GL_INVALID_OPERATION);
	}

	void glLinkProgramARB(GLhandleARB programObj)
	{
		GetArbObject(programObj).AsProgram().Link();
	}

	void glUseProgramObjectARB(GLhandleARB programObj)
	{
		GetContext()->GetShaderLayer()->UseProgram(GetArbProgram(programObj));
	}

	void glValidateProgramARB(GLhandleARB programObj)
	{
		GetArbObject(programObj).AsProgram().Validate();
	}

	void glGetObjectParameterfvARB(GLhandleARB obj, GLenum pname, float *params)
	{
		GetArbObject(obj).GetParameter(pname, *reinterpret_cast<float(*)[]>(params));
	}

	void glGetObjectParameterivARB(GLhandleARB obj, GLenum pname, int *params)
	{
		GetArbObject(obj).GetParameter(pname, *reinterpret_cast<int(*)[]>(params));
	}

	void glGetInfoLogARB(GLhandleARB obj, GLsizei maxLength, GLsizei *length, GLchar *infoLog)
	{
		if (maxLength >= 1)
		{
			if (length)
				*length = 0;

			infoLog[0] = '\0';
		}
	}

	void glGetAttachedObjectsARB(GLhandleARB containerObj, GLsizei maxCount, GLsizei *count, GLhandleARB *obj)
	{
		GetArbObject(containerObj).AsProgram().GetAttachedShaders(maxCount, count, obj);

		size_t checkCount = min(*count, maxCount);
		for (size_t i = 0; i < checkCount; ++i)
			obj[i] = ArbObjectManager::Instance.FindObject(GetContext()->GetShaderLayer()->GetShader(obj[i])).Handle;
	}

	void glGetShaderSourceARB(GLhandleARB obj, GLsizei maxLength, GLsizei *length, GLchar *source)
	{
		glGetShaderSource(GetArbObject(obj).AsShader().Id, maxLength, length, source);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDeleteObjectARB);
DEFINE_PROCEDURE(glGetHandleARB);
DEFINE_PROCEDURE(glDetachObjectARB);
DEFINE_PROCEDURE(glCreateShaderObjectARB);
DEFINE_PROCEDURE(glShaderSourceARB);
DEFINE_PROCEDURE(glCompileShaderARB);
DEFINE_PROCEDURE(glCreateProgramObjectARB);
DEFINE_PROCEDURE(glAttachObjectARB);
DEFINE_PROCEDURE(glLinkProgramARB);
DEFINE_PROCEDURE(glUseProgramObjectARB);
DEFINE_PROCEDURE(glValidateProgramARB);
DEFINE_PROCEDURE(glGetObjectParameterfvARB);
DEFINE_PROCEDURE(glGetObjectParameterivARB);
DEFINE_PROCEDURE(glGetInfoLogARB);
DEFINE_PROCEDURE(glGetAttachedObjectsARB);
DEFINE_PROCEDURE(glGetShaderSourceARB);
