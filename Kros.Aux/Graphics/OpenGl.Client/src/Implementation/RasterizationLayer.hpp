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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_RasterizationLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_RasterizationLayer_hpp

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

namespace Kros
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
