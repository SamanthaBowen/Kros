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

#include "178_gpu_shader_int64.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_ARB(extName, name) \
	decltype(extName :: name) \
	extName :: name = \
	GetOriginalGl< std::remove_pointer_t<decltype(extName :: name)> >("gl" #name "ARB")
#define DEFINE_ORIGINAL_GL_ARB_178(name) DEFINE_ORIGINAL_ARB(gl_arb_178, name)

// GetUniform
DEFINE_ORIGINAL_GL_ARB_178(GetUniformi64v);
DEFINE_ORIGINAL_GL_ARB_178(GetUniformui64v);
DEFINE_ORIGINAL_GL_ARB_178(GetnUniformi64v);
DEFINE_ORIGINAL_GL_ARB_178(GetnUniformui64v);

// ProgramUniform
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform1i64);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform1i64v);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform1ui64);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform1ui64v);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform2i64v);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform2ui64v);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform3i64v);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform3ui64v);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform4i64v);
DEFINE_ORIGINAL_GL_ARB_178(ProgramUniform4ui64v);
