#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_RasterizationLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_RasterizationLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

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
	class Context;

	class RasterizationLayer
	{
		friend class Context;

		public:
			// TODO: Get/Set IsFaceCullingEnabled
			// TODO: GetCullFaces
			void SetCullFaces(GLenum mode);

			// TODO: Get/Set FrontFace
			void SetFrontFace(GLenum mode);

			// TODO: Get Multisample
			// TODO: Get/Set LineWidth
			// TODO: Get/Set MinSampleShading
			// TODO: Get/Set PointParameter
			// TODO: Get/Set PointSize

			// TODO: GetPolygonMode
			void SetPolygonMode(GLenum face, GLenum mode);

			// TODO: Get/Set IsPolygonOffset{Fill/Line/Point}Enabled
			// TODO: GetPolygonOffsetFactor
			// TODO: GetPolygonOffsetUnits
			void SetPolygonOffset(GLfloat factor, GLfloat units);
		private:
			constexpr RasterizationLayer() = default;
	};
}
}
}
}
}

#endif
