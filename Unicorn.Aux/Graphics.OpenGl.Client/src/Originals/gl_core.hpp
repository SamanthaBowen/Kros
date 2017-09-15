#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#define DECLARE_ORIGINAL_GL(name) extern decltype(gl ## name) *const name

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
namespace Originals
{
	namespace gl_core
	{
		DECLARE_ORIGINAL_GL(Disable);
		DECLARE_ORIGINAL_GL(Disablei);
		DECLARE_ORIGINAL_GL(Enable);
		DECLARE_ORIGINAL_GL(Enablei);
		DECLARE_ORIGINAL_GL(IsEnabled);
		DECLARE_ORIGINAL_GL(IsEnabledi);

		// Buffer Objects
		DECLARE_ORIGINAL_GL(BindBuffer);
		DECLARE_ORIGINAL_GL(BufferData);
		DECLARE_ORIGINAL_GL(GenBuffers);

		// Context
		DECLARE_ORIGINAL_GL(DebugMessageCallback);
		DECLARE_ORIGINAL_GL(DebugMessageControl);
		DECLARE_ORIGINAL_GL(Finish);
		DECLARE_ORIGINAL_GL(Flush);

		// Error
		DECLARE_ORIGINAL_GL(GetError);

		// Framebuffer
		DECLARE_ORIGINAL_GL(BindFramebuffer);
		DECLARE_ORIGINAL_GL(BlendEquationSeparate);
		DECLARE_ORIGINAL_GL(BlendEquationSeparatei);
		DECLARE_ORIGINAL_GL(BlendFuncSeparate);
		DECLARE_ORIGINAL_GL(BlendFuncSeparatei);
		DECLARE_ORIGINAL_GL(Clear);
		DECLARE_ORIGINAL_GL(ClearColor);
		DECLARE_ORIGINAL_GL(DeleteFramebuffers);
		DECLARE_ORIGINAL_GL(DrawBuffer);
		DECLARE_ORIGINAL_GL(FramebufferTexture);
		DECLARE_ORIGINAL_GL(FramebufferTexture1D);
		DECLARE_ORIGINAL_GL(FramebufferTexture2D);
		DECLARE_ORIGINAL_GL(FramebufferTexture3D);
		DECLARE_ORIGINAL_GL(GenFramebuffers);
		DECLARE_ORIGINAL_GL(ReadBuffer);
		DECLARE_ORIGINAL_GL(ReadPixels);

		// Get
		DECLARE_ORIGINAL_GL(GetBooleanv);
		DECLARE_ORIGINAL_GL(GetDoublev);
		DECLARE_ORIGINAL_GL(GetFloatv);
		DECLARE_ORIGINAL_GL(GetIntegerv);
		DECLARE_ORIGINAL_GL(GetInteger64v);
		DECLARE_ORIGINAL_GL(GetPointerv);
		DECLARE_ORIGINAL_GL(GetString);
		DECLARE_ORIGINAL_GL(GetBooleani_v);
		DECLARE_ORIGINAL_GL(GetDoublei_v);
		DECLARE_ORIGINAL_GL(GetFloati_v);
		DECLARE_ORIGINAL_GL(GetIntegeri_v);
		DECLARE_ORIGINAL_GL(GetInteger64i_v);
		DECLARE_ORIGINAL_GL(GetStringi);

		// Program
		DECLARE_ORIGINAL_GL(AttachShader);
		DECLARE_ORIGINAL_GL(BindAttribLocation);
		DECLARE_ORIGINAL_GL(CreateProgram);
		DECLARE_ORIGINAL_GL(DeleteProgram);
		DECLARE_ORIGINAL_GL(DetachShader);
		DECLARE_ORIGINAL_GL(GetActiveUniform);
		DECLARE_ORIGINAL_GL(GetAttachedShaders);
		DECLARE_ORIGINAL_GL(GetProgramiv);
		DECLARE_ORIGINAL_GL(GetUniformfv);
		DECLARE_ORIGINAL_GL(GetUniformiv);
		DECLARE_ORIGINAL_GL(GetUniformuiv);
		DECLARE_ORIGINAL_GL(GetUniformdv);
		DECLARE_ORIGINAL_GL(GetUniformLocation);
		DECLARE_ORIGINAL_GL(LinkProgram);
		DECLARE_ORIGINAL_GL(UseProgram);
		DECLARE_ORIGINAL_GL(ValidateProgram);

		// Program Uniforms
		DECLARE_ORIGINAL_GL(ProgramUniform1f);
		DECLARE_ORIGINAL_GL(ProgramUniform2f);
		DECLARE_ORIGINAL_GL(ProgramUniform3f);
		DECLARE_ORIGINAL_GL(ProgramUniform4f);
		DECLARE_ORIGINAL_GL(ProgramUniform1i);
		DECLARE_ORIGINAL_GL(ProgramUniform2i);
		DECLARE_ORIGINAL_GL(ProgramUniform3i);
		DECLARE_ORIGINAL_GL(ProgramUniform4i);
		DECLARE_ORIGINAL_GL(ProgramUniform1ui);
		DECLARE_ORIGINAL_GL(ProgramUniform2ui);
		DECLARE_ORIGINAL_GL(ProgramUniform3ui);
		DECLARE_ORIGINAL_GL(ProgramUniform4ui);
		DECLARE_ORIGINAL_GL(ProgramUniform1fv);
		DECLARE_ORIGINAL_GL(ProgramUniform2fv);
		DECLARE_ORIGINAL_GL(ProgramUniform3fv);
		DECLARE_ORIGINAL_GL(ProgramUniform4fv);
		DECLARE_ORIGINAL_GL(ProgramUniform1iv);
		DECLARE_ORIGINAL_GL(ProgramUniform2iv);
		DECLARE_ORIGINAL_GL(ProgramUniform3iv);
		DECLARE_ORIGINAL_GL(ProgramUniform4iv);
		DECLARE_ORIGINAL_GL(ProgramUniform1uiv);
		DECLARE_ORIGINAL_GL(ProgramUniform2uiv);
		DECLARE_ORIGINAL_GL(ProgramUniform3uiv);
		DECLARE_ORIGINAL_GL(ProgramUniform4uiv);
		DECLARE_ORIGINAL_GL(ProgramUniformMatrix2fv);
		DECLARE_ORIGINAL_GL(ProgramUniformMatrix3fv);
		DECLARE_ORIGINAL_GL(ProgramUniformMatrix4fv);

		// Shader
		DECLARE_ORIGINAL_GL(CompileShader);
		DECLARE_ORIGINAL_GL(CreateShader);
		DECLARE_ORIGINAL_GL(DeleteShader);
		DECLARE_ORIGINAL_GL(GetShaderiv);
		DECLARE_ORIGINAL_GL(GetShaderSource);
		DECLARE_ORIGINAL_GL(ShaderSource);

		// Texture
		DECLARE_ORIGINAL_GL(ActiveTexture);
		DECLARE_ORIGINAL_GL(BindTexture);
		DECLARE_ORIGINAL_GL(DeleteTextures);
		DECLARE_ORIGINAL_GL(GenTextures);
		DECLARE_ORIGINAL_GL(TexImage1D);
		DECLARE_ORIGINAL_GL(TexImage2D);
		DECLARE_ORIGINAL_GL(TexImage3D);
		DECLARE_ORIGINAL_GL(TexParameterf);
		DECLARE_ORIGINAL_GL(TexParameteri);
		DECLARE_ORIGINAL_GL(PixelStoref);
		DECLARE_ORIGINAL_GL(PixelStorei);

		// Vertex Array Objects
		DECLARE_ORIGINAL_GL(BindVertexArray);
		DECLARE_ORIGINAL_GL(DeleteVertexArrays);
		DECLARE_ORIGINAL_GL(DisableVertexAttribArray);
		DECLARE_ORIGINAL_GL(EnableVertexAttribArray);
		DECLARE_ORIGINAL_GL(GenVertexArrays);
		DECLARE_ORIGINAL_GL(VertexAttribPointer);
		DECLARE_ORIGINAL_GL(VertexAttribIPointer);
		DECLARE_ORIGINAL_GL(VertexAttribLPointer);

		// Vertex Array Object Drawing
		DECLARE_ORIGINAL_GL(DrawArrays);

		// Viewport
		DECLARE_ORIGINAL_GL(Viewport);
		DECLARE_ORIGINAL_GL(Scissor);
	}
}
}
}
}
}
}

#endif
