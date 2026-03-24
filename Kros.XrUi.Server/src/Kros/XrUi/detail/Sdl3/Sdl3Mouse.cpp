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

#include "Sdl3Mouse.hpp"

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <Kros/Aux/Input/Components/Generic.hpp>
#include <Kros/Aux/Input/Components/Mouse.hpp>

#include "Kros/XrUi/Input/Components/Sdl3.hpp"

#include "Sdl3Window.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;
using namespace Kros::Aux::Input::Variables;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Input::Components;

namespace
{
	optional<Component<void>> TryGetKrosMouseButtonComponent(uint8_t button)
	{
		switch (button)
		{
			case SDL_BUTTON_LEFT:
				return Mouse::PrimaryButton;
			case SDL_BUTTON_MIDDLE:
				return Mouse::TertiaryButton;
			case SDL_BUTTON_RIGHT:
				return Mouse::SecondaryButton;
			case SDL_BUTTON_X1:
				return Mouse::BackButton;
			case SDL_BUTTON_X2:
				return Mouse::ForwardButton;
		}

		return nullopt;
	}

	struct Button
	{
		StorageVariable<bool>* Click;
	};

	Controller::ControllerBuilder CreateMouseBuilder()
	{
		auto controllerBuilder = Controller::ControllerBuilder();

		controllerBuilder.AddField(Mouse::Pointer);

		for
		(
			const auto button :
			{ Mouse::PrimaryButton, Mouse::SecondaryButton, Mouse::TertiaryButton, Mouse::BackButton, Mouse::ForwardButton }
		)
			controllerBuilder.AddField(button / Generic::Click, false);

		controllerBuilder.AddField(Mouse::ScrollWheelVertical);
		controllerBuilder.AddField(Mouse::ScrollWheelHorizontal, 0.0);

		controllerBuilder.AddField(Sdl3::Mouse::PointerPositionInWindowSpace, vec<double, 2> { 0.0, 0.0 });
		
		return controllerBuilder;
	}
}

struct Sdl3Mouse::Impl
{
	SimpleSignal<vec<double, 2>>* Pointer;
	std::map<uint8_t, Button> Buttons;
	SimpleSignal<double>* ScrollWheelVertical;
	StorageVariable<double>* ScrollWheelHorizontal;

	StorageVariable<vec<double, 2>>* PointerPositionInWindowSpace;
};

bool Sdl3Mouse::GetCursorIsVisible()
{
	return SDL_CursorVisible();
}

void Sdl3Mouse::SetCursorIsVisible(bool cursorIsVisible)
{
	bool result;

	if (cursorIsVisible)
		result = SDL_ShowCursor();
	else
		result = SDL_HideCursor();

	if (!result)
		throw logic_error("SDL mouse cursor visibility change failed.");
}

void Sdl3Mouse::SetCursorPositionInWindow(Sdl3Window* window, vec<float, 2> position)
{
	SDL_WarpMouseInWindow(window->GetSdlWindow(), X(position), Y(position));
}

Sdl3Mouse::Sdl3Mouse(SDL_MouseID id) :
	Controller(CreateMouseBuilder()),
	mId(id),
	mImpl(make_unique<Impl>())
{
	mImpl->Pointer = Access<shared_ptr<SimpleSignal<vec<double, 2>>>>(Mouse::Pointer).get();
	
	mImpl->Buttons.emplace(SDL_BUTTON_LEFT, Access<shared_ptr<StorageVariable<bool>>>(Mouse::PrimaryButton / Generic::Click).get());
	mImpl->Buttons.emplace(SDL_BUTTON_MIDDLE, Access<shared_ptr<StorageVariable<bool>>>(Mouse::TertiaryButton / Generic::Click).get());
	mImpl->Buttons.emplace(SDL_BUTTON_RIGHT, Access<shared_ptr<StorageVariable<bool>>>(Mouse::SecondaryButton / Generic::Click).get());
	mImpl->Buttons.emplace(SDL_BUTTON_X1, Access<shared_ptr<StorageVariable<bool>>>(Mouse::BackButton / Generic::Click).get());
	mImpl->Buttons.emplace(SDL_BUTTON_X2, Access<shared_ptr<StorageVariable<bool>>>(Mouse::ForwardButton / Generic::Click).get());

	mImpl->ScrollWheelVertical = Access<shared_ptr<SimpleSignal<double>>>(Mouse::ScrollWheelVertical).get();
	mImpl->ScrollWheelHorizontal = Access<shared_ptr<StorageVariable<double>>>(Mouse::ScrollWheelHorizontal).get();

	mImpl->PointerPositionInWindowSpace = Access<shared_ptr<StorageVariable<vec<double, 2>>>>(Sdl3::Mouse::PointerPositionInWindowSpace).get();
}

Sdl3Mouse::~Sdl3Mouse()
{
}

void Sdl3Mouse::HandleEvent(const SDL_MouseMotionEvent& event)
{
	mImpl->Pointer->Signal({event.xrel, event.yrel});
	mImpl->PointerPositionInWindowSpace->SetValue({event.x, event.y});
}

void Sdl3Mouse::HandleEvent(const SDL_MouseButtonEvent& event)
{
	switch (event.type)
	{
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		case SDL_EVENT_MOUSE_BUTTON_UP:
		{
			auto& button = mImpl->Buttons.at(event.button);
			const auto oldValue = button.Click->GetValue();
			button.Click->SetValue(event.down);
			mButtonClickChanged(TryGetKrosMouseButtonComponent(event.button).value(), oldValue, event.down);
		}
			break;
	}
}

void Sdl3Mouse::HandleEvent(const SDL_MouseWheelEvent& event)
{
	if (event.y != 0)
		mImpl->ScrollWheelVertical->Signal(event.y);

	mImpl->ScrollWheelHorizontal->SetValue(event.x);
}
