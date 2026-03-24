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

#ifndef Kros_XrUi_Layers_WrapperLayer_hpp
#define Kros_XrUi_Layers_WrapperLayer_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include "Kros/XrUi/Layer.hpp"

namespace Kros::XrUi::Layers
{
	/*!
		\brief A wrapper for an inner Layer that can be changed at runtime.

		This is useful for reserving a slot in a Viewer's Layer list that can be filled and swapped later without direct access to the Viewer.
	*/
	class WrapperLayer :
		public Layer
	{
		public:
			WrapperLayer(const WrapperLayer &other) = delete;
			WrapperLayer(WrapperLayer &&other) = delete;

			WrapperLayer();
			WrapperLayer(std::shared_ptr<Layer> innerLayer);

			std::shared_ptr<Layer> GetInnerLayer();
			void SetInnerLayer(std::shared_ptr<Layer> innerLayer);
		protected:
			virtual void HandleViewerAdded(Viewer *viewer) override;
			virtual void HandleViewerRemoved(Viewer *viewer) override;

			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			std::shared_ptr<Layer> mInnerLayer;
			std::unordered_map<const Viewer *, cupl::registration<Viewer *>> mViewerRegistrations;
	};
}

#endif
