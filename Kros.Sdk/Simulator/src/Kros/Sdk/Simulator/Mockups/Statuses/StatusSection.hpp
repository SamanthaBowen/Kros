#ifndef Kros_Sdk_Simulator_Mockups_Statuses_StatusSection_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_StatusSection_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include <Kros/XrUi/Widgets/Section.hpp>

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Section in StatusWindow for monitoring system status or controlling a service.
	class StatusSection :
		public XrUi::Widgets::Section
	{
		public:
			StatusSection(Utils::Text::utf8 name, const Aux::Graphics::Colors::Color &color);
	};
}

#endif
