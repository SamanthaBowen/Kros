#include "SolidColorLayer.hpp"

#include "Kros/XrUi/Scenes/Images/Image2d.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media::Video;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Layers;
using namespace Kros::XrUi::Scenes;

SolidColorLayer::SolidColorLayer(Colora color, PixelImageEncoding imageEncoding)
{
	Image2d image(imageEncoding, 1, 1);
	image.GetPixelBuffer().at(0) = color;

	mTexture = Renderer::GetInstance()->MakeImage(move(image));
}

SolidColorLayer::~SolidColorLayer()
{
}

LayerFrame SolidColorLayer::Render(const Viewer *viewer)
{
	LayerFrame frame(viewer->GetSpace());

	for (const auto view : viewer->GetViews())
		frame.SetViewImage(view, Render(view));

	return frame;
}

LayerViewImage SolidColorLayer::Render(const View *view)
{
	return LayerViewImage(view->GetFov(), vec<size_t, 2> { 1, 1 }, mTexture);
}
