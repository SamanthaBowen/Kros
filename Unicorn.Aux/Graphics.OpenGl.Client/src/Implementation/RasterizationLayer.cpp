#include "RasterizationLayer.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Rasterization.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void RasterizationLayer::SetCullFaces(GLenum mode)
{
	Originals::gl_core::CullFace(mode);
}

void RasterizationLayer::SetFrontFace(GLenum mode)
{
	Originals::gl_core::FrontFace(mode);
}

void RasterizationLayer::SetPolygonMode(GLenum face, GLenum mode)
{
	Originals::gl_core::PolygonMode(face, mode);
}

void RasterizationLayer::SetPolygonOffset(GLfloat factor, GLfloat units)
{
	Originals::gl_core::PolygonOffset(factor, units);
}
