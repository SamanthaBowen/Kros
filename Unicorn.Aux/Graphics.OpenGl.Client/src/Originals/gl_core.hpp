#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

#include "gl_core/BufferObject.hpp"
#include "gl_core/Framebuffer.hpp"
#include "gl_core/Program.hpp"
#include "gl_core/Texture.hpp"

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

		// Context
		DECLARE_ORIGINAL_GL(DebugMessageCallback);
		DECLARE_ORIGINAL_GL(DebugMessageControl);
		DECLARE_ORIGINAL_GL(Finish);
		DECLARE_ORIGINAL_GL(Flush);

		// Error
		DECLARE_ORIGINAL_GL(GetError);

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

		// Labels
		DECLARE_ORIGINAL_GL(ObjectLabel);
		DECLARE_ORIGINAL_GL(ObjectPtrLabel);
		DECLARE_ORIGINAL_GL(GetObjectLabel);
		DECLARE_ORIGINAL_GL(GetObjectPtrLabel);

		// Post Fragment
		DECLARE_ORIGINAL_GL(DepthFunc);
		DECLARE_ORIGINAL_GL(StencilFunc);
		DECLARE_ORIGINAL_GL(StencilFuncSeparate);
		DECLARE_ORIGINAL_GL(StencilOp);
		DECLARE_ORIGINAL_GL(StencilOpSeparate);

		// Rasterization
		DECLARE_ORIGINAL_GL(CullFace);
		DECLARE_ORIGINAL_GL(FrontFace);
		DECLARE_ORIGINAL_GL(PolygonMode);
		DECLARE_ORIGINAL_GL(PolygonOffset);

		// Shader
		DECLARE_ORIGINAL_GL(CompileShader);
		DECLARE_ORIGINAL_GL(CreateShader);
		DECLARE_ORIGINAL_GL(DeleteShader);
		DECLARE_ORIGINAL_GL(GetShaderiv);
		DECLARE_ORIGINAL_GL(GetShaderSource);
		DECLARE_ORIGINAL_GL(ShaderSource);

		// Syncs
		DECLARE_ORIGINAL_GL(ClientWaitSync);
		DECLARE_ORIGINAL_GL(DeleteSync);
		DECLARE_ORIGINAL_GL(FenceSync);
		DECLARE_ORIGINAL_GL(GetSynciv);
		DECLARE_ORIGINAL_GL(WaitSync);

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
		DECLARE_ORIGINAL_GL(DrawElements);
		DECLARE_ORIGINAL_GL(DrawElementsBaseVertex);

		// Viewport
		DECLARE_ORIGINAL_GL(DepthRange);
		DECLARE_ORIGINAL_GL(DepthRangef);
		DECLARE_ORIGINAL_GL(DepthRangeIndexed);
		DECLARE_ORIGINAL_GL(ScissorIndexed);
		DECLARE_ORIGINAL_GL(ScissorIndexedv);
		DECLARE_ORIGINAL_GL(ViewportIndexedf);
		DECLARE_ORIGINAL_GL(ViewportIndexedfv);
	}
}
}
}
}
}
}

#endif
