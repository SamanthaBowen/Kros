#ifndef Kros_XrUi_detail_Sdl3KeyboardProvider_hpp
#define Kros_XrUi_detail_Sdl3KeyboardProvider_hpp

#include <memory>
#include <SDL3/SDL_events.h>
#include <Kros/Aux/Input/ControllerProvider.hpp>

#include "Sdl3Keyboard.hpp"

namespace Kros::XrUi::detail
{
	class Sdl3KeyboardProvider :
		public Aux::Input::ControllerProvider
	{
		public:
			static Sdl3KeyboardProvider* GetInstance();

			std::vector<std::shared_ptr<Sdl3Keyboard>> GetControllers() const;
		private:
			struct Impl;

			Sdl3KeyboardProvider();
			~Sdl3KeyboardProvider();

			std::unique_ptr<Impl> mImpl;

			void HandleDeviceEvent(const SDL_KeyboardDeviceEvent& event);
			void HandleEvent(const SDL_KeyboardEvent& event);
	};
}

#endif
