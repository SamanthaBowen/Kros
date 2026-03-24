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

#ifndef Kros_Aux_X11_Protocol_Requests_01_CreateWindow_hpp
#define Kros_Aux_X11_Protocol_Requests_01_CreateWindow_hpp

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Resources/Window.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	class CreateWindow final :
		public Request
	{
		public:
			class Reply;

			CreateWindow(Client &client, const LowProtocol::RawRequest &request);

			uint8_t GetDepth() const;
			uint32_t GetId() const;
			Window *GetParent() const;
			Point GetPoint() const;
			Size GetSize() const;
			uint16_t GetBorderThickness() const;
			WindowClass GetClass() const;
			Visual *GetVisual() const;
			const WindowOptions &GetOptions() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			uint8_t mDepth;
			uint32_t mId;
			Window *mParent;
			Point mPoint;
			Size mSize;
			uint16_t mBorderThickness;
			WindowClass mClass;
			Visual *mVisual;
			WindowOptions mOptions;
	};

	inline uint8_t CreateWindow::GetDepth() const
	{
		return mDepth;
	}

	inline uint32_t CreateWindow::GetId() const
	{
		return mId;
	}

	inline Window *CreateWindow::GetParent() const
	{
		return mParent;
	}

	inline Point CreateWindow::GetPoint() const
	{
		return mPoint;
	}

	inline Size CreateWindow::GetSize() const
	{
		return mSize;
	}

	inline uint16_t CreateWindow::GetBorderThickness() const
	{
		return mBorderThickness;
	}

	inline WindowClass CreateWindow::GetClass() const
	{
		return mClass;
	}

	inline Visual *CreateWindow::GetVisual() const
	{
		return mVisual;
	}

	inline const WindowOptions &CreateWindow::GetOptions() const
	{
		return mOptions;
	}
}

#endif
