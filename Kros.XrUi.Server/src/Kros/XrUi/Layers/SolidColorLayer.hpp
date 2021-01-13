#ifndef Kros_XrUi_Layers_SolidColorLayer_hpp
#define Kros_XrUi_Layers_SolidColorLayer_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include "Kros/XrUi/Layer.hpp"

namespace Kros::XrUi::Layers
{
	//! \brief A virtual reality (VR) Layer where the virtual reality consists of a single color.
	class SolidColorLayer :
		public Layer
	{
		public:
			SolidColorLayer(const SolidColorLayer &other) = delete;
			SolidColorLayer(SolidColorLayer &&other) = delete;

			SolidColorLayer(Aux::Graphics::Colors::Colora color, Aux::Media::Video::PixelImageEncoding imageEncoding);
			~SolidColorLayer();
		protected:
			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			std::shared_ptr<Ogre::GL3PlusTexture> mTexture;

			LayerViewImage Render(const View *view);
	};
}

#endif
