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

#ifndef Kros_Aux_X11_Protocol_Requests_12_ConfigureWindow_hpp
#define Kros_Aux_X11_Protocol_Requests_12_ConfigureWindow_hpp

#include <optional>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Resources/Window.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	enum class WindowStackMode :
		uint32_t
	{
		Above		= 0,
		Below		= 1,
		TopIf		= 2,
		BottomIf	= 3,
		Opposite	= 4,
	};

	class ConfigureWindow final :
		public Request
	{
		public:
			class Reply;

			ConfigureWindow(Client &client, const LowProtocol::RawRequest &request);

			Window *GetWindow() const;
			std::optional<int16_t> GetX() const;
			std::optional<int16_t> GetY() const;
			std::optional<uint16_t> GetWidth() const;
			std::optional<uint16_t> GetHeight() const;
			std::optional<uint16_t> GetBorderThickness() const;
			std::optional<Window*> GetSibling() const;
			std::optional<WindowStackMode> GetStackMode() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			uint8_t mPad;
			Window *mWindow;

			std::optional<int16_t> mX;
			std::optional<int16_t> mY;
			std::optional<uint16_t> mWidth;
			std::optional<uint16_t> mHeight;
			std::optional<uint16_t> mBorderThickness;
			std::optional<Window*> mSibling;
			std::optional<WindowStackMode> mStackMode;
	};

	inline Window *ConfigureWindow::GetWindow() const
	{
		return mWindow;
	}

	inline std::optional<int16_t> ConfigureWindow::GetX() const
	{
		return mX;
	}

	inline std::optional<int16_t> ConfigureWindow::GetY() const
	{
		return mY;
	}

	inline std::optional<uint16_t> ConfigureWindow::GetWidth() const
	{
		return mWidth;
	}

	inline std::optional<uint16_t> ConfigureWindow::GetHeight() const
	{
		return mWidth;
	}

	inline std::optional<uint16_t> ConfigureWindow::GetBorderThickness() const
	{
		return mBorderThickness;
	}

	inline std::optional<Window*> ConfigureWindow::GetSibling() const
	{
		return mSibling;
	}

	inline std::optional<WindowStackMode> ConfigureWindow::GetStackMode() const
	{
		return mStackMode;
	}
}

#endif
