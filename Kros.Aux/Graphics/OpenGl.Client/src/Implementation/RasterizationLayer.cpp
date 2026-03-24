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

#include "RasterizationLayer.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Rasterization.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

bool RasterizationLayer::GetIsDiscardAllEnabled()
{
	return Originals::gl_core::IsEnabled(GL_RASTERIZER_DISCARD);
}

void RasterizationLayer::SetIsDiscardAllEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_RASTERIZER_DISCARD);
	else
		Originals::gl_core::Disable(GL_RASTERIZER_DISCARD);
}

bool RasterizationLayer::GetIsFaceCullingEnabled()
{
	return Originals::gl_core::IsEnabled(GL_CULL_FACE);
}

void RasterizationLayer::SetIsFaceCullingEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_CULL_FACE);
	else
		Originals::gl_core::Disable(GL_CULL_FACE);
}

void RasterizationLayer::SetCullFaces(GLenum mode)
{
	Originals::gl_core::CullFace(mode);
}

void RasterizationLayer::SetFrontFace(GLenum mode)
{
	Originals::gl_core::FrontFace(mode);
}

GLfloat RasterizationLayer::GetPointSize()
{
	GLfloat result;

	OriginalGet(GL_POINT_SIZE, &result);
	return result;
}

void RasterizationLayer::SetPointSize(GLfloat size)
{
	Originals::gl_core::PointSize(size);
}

void RasterizationLayer::SetPolygonMode(GLenum face, GLenum mode)
{
	Originals::gl_core::PolygonMode(face, mode);
}

bool RasterizationLayer::GetIsPolygonOffsetFillEnabled()
{
	return Originals::gl_core::IsEnabled(GL_POLYGON_OFFSET_FILL);
}

void RasterizationLayer::SetIsPolygonOffsetFillEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_POLYGON_OFFSET_FILL);
	else
		Originals::gl_core::Disable(GL_POLYGON_OFFSET_FILL);
}

bool RasterizationLayer::GetIsPolygonOffsetLineEnabled()
{
	return Originals::gl_core::IsEnabled(GL_POLYGON_OFFSET_LINE);
}

void RasterizationLayer::SetIsPolygonOffsetLineEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_POLYGON_OFFSET_LINE);
	else
		Originals::gl_core::Disable(GL_POLYGON_OFFSET_LINE);
}

bool RasterizationLayer::GetIsPolygonOffsetPointEnabled()
{
	return Originals::gl_core::IsEnabled(GL_POLYGON_OFFSET_POINT);
}

void RasterizationLayer::SetIsPolygonOffsetPointEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_POLYGON_OFFSET_POINT);
	else
		Originals::gl_core::Disable(GL_POLYGON_OFFSET_POINT);
}

void RasterizationLayer::SetPolygonOffset(GLfloat factor, GLfloat units)
{
	Originals::gl_core::PolygonOffset(factor, units);
}
