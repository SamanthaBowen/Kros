#ifndef Unicorn_Aux_X11_Protocol_Requests_01_CreateWindow_hpp
#define Unicorn_Aux_X11_Protocol_Requests_01_CreateWindow_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Resources/Window.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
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
