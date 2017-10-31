#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

#include "gl_core/BufferObject.hpp"
#include "gl_core/Enable.hpp"
#include "gl_core/Framebuffer.hpp"
#include "gl_core/Get.hpp"
#include "gl_core/PostFragment.hpp"
#include "gl_core/Program.hpp"
#include "gl_core/ProgramPipeline.hpp"
#include "gl_core/Shader.hpp"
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
		// Context
		DECLARE_ORIGINAL_GL(DebugMessageCallback);
		DECLARE_ORIGINAL_GL(DebugMessageControl);
		DECLARE_ORIGINAL_GL(Finish);
		DECLARE_ORIGINAL_GL(Flush);

		// Error
		DECLARE_ORIGINAL_GL(GetError);

		// Labels
		DECLARE_ORIGINAL_GL(ObjectLabel);
		DECLARE_ORIGINAL_GL(ObjectPtrLabel);
		DECLARE_ORIGINAL_GL(GetObjectLabel);
		DECLARE_ORIGINAL_GL(GetObjectPtrLabel);

		// Rasterization
		DECLARE_ORIGINAL_GL(CullFace);
		DECLARE_ORIGINAL_GL(FrontFace);
		DECLARE_ORIGINAL_GL(PolygonMode);
		DECLARE_ORIGINAL_GL(PolygonOffset);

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
		DECLARE_ORIGINAL_GL(DrawRangeElements);
		DECLARE_ORIGINAL_GL(DrawRangeElementsBaseVertex);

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
