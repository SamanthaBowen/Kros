#ifndef Kros_Aux_Input_Sdl3KeycodeMapping_hpp
#define Kros_Aux_Input_Sdl3KeycodeMapping_hpp

#include <unordered_map>
#include <SDL3/SDL_keycode.h>

#include "Kros/Aux/Input/Component.hpp"

namespace Kros::Aux::Input
{
	class Sdl3KeycodeMapping
	{
		public:
			Sdl3KeycodeMapping();

			Component<void> GetKrosComponent(SDL_Keycode sdl) const;
			std::optional<SDL_Keycode> TryGetSdl3Keycode(Component<void> kros) const;
		private:
			std::unordered_map<Component<void>, SDL_Keycode> sdlKeycodesByComponent;
			std::unordered_map<SDL_Keycode, Component<void>> componentsBySdlKeycode;

			void AddMapping(SDL_Keycode sdlKeycode, Component<void> component);
	};

	Component<void> Sdl3KeycodeMapping::GetKrosComponent(SDL_Keycode sdl) const
	{
		return componentsBySdlKeycode.at(sdl);
	}

	std::optional<SDL_Keycode> Sdl3KeycodeMapping::TryGetSdl3Keycode(Component<void> kros) const
	{
		const auto iter = sdlKeycodesByComponent.find(std::move(kros));

		if (iter != sdlKeycodesByComponent.end())
			return iter->second;
		else
			return std::nullopt;
	}
}

#endif
