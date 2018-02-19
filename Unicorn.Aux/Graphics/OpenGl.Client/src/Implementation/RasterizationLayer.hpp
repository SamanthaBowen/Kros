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
	class Context;

	class RasterizationLayer
	{
		friend class Context;

		public:
			bool GetIsDiscardAllEnabled();
			void SetIsDiscardAllEnabled(bool enabled);

			bool GetIsFaceCullingEnabled();
			void SetIsFaceCullingEnabled(bool enabled);
			// TODO: GetCullFaces
			void SetCullFaces(GLenum mode);

			// TODO: Get/Set FrontFace
			void SetFrontFace(GLenum mode);

			// TODO: Get Multisample
			// TODO: Get/Set LineWidth
			// TODO: Get/Set MinSampleShading
			// TODO: Get/Set PointParameter
			// TODO: Get/Set PointSize
			GLfloat GetPointSize();
			void SetPointSize(GLfloat size);

			// TODO: GetPolygonMode
			void SetPolygonMode(GLenum face, GLenum mode);

			// TODO: Get/Set IsPolygonOffset{Fill/Line/Point}Enabled
			bool GetIsPolygonOffsetFillEnabled();
			void SetIsPolygonOffsetFillEnabled(bool enabled);
			bool GetIsPolygonOffsetLineEnabled();
			void SetIsPolygonOffsetLineEnabled(bool enabled);
			bool GetIsPolygonOffsetPointEnabled();
			void SetIsPolygonOffsetPointEnabled(bool enabled);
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

#endif
