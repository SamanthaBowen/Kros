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

#ifndef Kros_Sdk_Simulator_Mockups_VrActivity_hpp
#define Kros_Sdk_Simulator_Mockups_VrActivity_hpp

#include <Kros/XrUi/Widgets/LayerPreview.hpp>

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	//! \brief Represents an Activity intended to be experienced as an immersive VR environment.
	class VrActivity :
		public Activity
	{
		public:
			VrActivity(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, ActivityIntent intent, std::shared_ptr<XrUi::Layer> layer);
			virtual ~VrActivity();

			std::shared_ptr<XrUi::Layer> GetLayer();

			bool GetIsFullspace() const;
			void SetIsFullspace(bool isFullspace);

			template <typename Handler>
			boost::signals2::connection AddIsFullspaceChangedHandler(Handler &&handler);
		private:
			std::shared_ptr<XrUi::Layer> mLayer;
			std::unique_ptr<XrUi::Widgets::LayerPreview> mLayerPreview;
			bool mIsFullspace;

			boost::signals2::connection mWindowChangedConnection;
	};
}

#endif
