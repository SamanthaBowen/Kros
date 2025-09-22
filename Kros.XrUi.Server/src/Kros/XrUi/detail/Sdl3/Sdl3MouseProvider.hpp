#ifndef Kros_XrUi_detail_Sdl3MouseProvider_hpp
#define Kros_XrUi_detail_Sdl3MouseProvider_hpp

#include <memory>
#include <SDL3/SDL_events.h>

#include "Sdl3Mouse.hpp"

namespace Kros::XrUi::detail
{
	class Sdl3MouseProvider
	{
		public:
			static Sdl3MouseProvider* GetInstance();

			std::vector<std::shared_ptr<Sdl3Mouse>> GetControllers() const;
		private:
			struct Impl;

			Sdl3MouseProvider();
			~Sdl3MouseProvider();

			std::unique_ptr<Impl> mImpl;

			void HandleDeviceEvent(const SDL_MouseDeviceEvent& event);
			void HandleButtonEvent(const SDL_MouseButtonEvent& event);
			void HandleMotionEvent(const SDL_MouseMotionEvent& event);
			void HandleWheelEvent(const SDL_MouseWheelEvent& event);
	};
}

#endif
