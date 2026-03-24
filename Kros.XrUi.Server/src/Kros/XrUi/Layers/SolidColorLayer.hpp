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
			Scenes::ImageHandle mTexture;

			LayerViewImage Render(const View *view);
	};
}

#endif
