#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_StatusSection_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_StatusSection_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <Unicorn/Xr/Widgets/Section.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Section in StatusWindow for monitoring system status or controlling a service.
	class StatusSection :
		public Xr::Widgets::Section
	{
		public:
			StatusSection(Utils::Text::utf8 name, const Aux::Graphics::Colors::Color &color);
	};
}

#endif
