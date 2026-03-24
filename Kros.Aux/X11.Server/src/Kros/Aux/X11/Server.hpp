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

#ifndef Kros_Aux_X11_Server_hpp
#define Kros_Aux_X11_Server_hpp

#include <chrono>
#include <memory>
#include <unordered_set>

#include "InputFocusFallback.hpp"
#include "SetupHandler.hpp"
#include "Screen.hpp"
#include "detail/Option.hpp"

#include "Protocol/RequestHandler.hpp"
#include "Protocol/Request.hpp"
#include "Protocol/Reply.hpp"
#include "Protocol/Error.hpp"
#include "Protocol/Event.hpp"

#include "detail/ExtensionManager.hpp"
#include "Atoms/detail/AtomManager.hpp"
#include "Resources/detail/ResourceManager.hpp"
#include "Visuals/detail/VisualManager.hpp"
#include "GlxFramebufferConfigs/detail/GlxFramebufferConfigManager.hpp"

namespace Kros::Aux::X11
{
	class Client;
	class Screen;
	class TrueServer;

	struct TimedPoint;

	namespace detail
	{
		class Timestamp;
	}

	namespace Protocol
	{
		class SetupResponse;
	}

	using InputFocusOption =
		detail::Option<Window*, InputFocusFallback>;

	class Server
	{
		friend X11::Client;
		friend X11::Screen;
		friend X11::TrueServer;
		friend X11::TimedPoint;
		friend Protocol::SetupResponse;

		public:
			Server();
			~Server();

			Client *AddClient(int fd);

			const detail::ExtensionManager &GetExtensionManager();
			bool TryGetExtension(const latin1 &name, Extension *&out);

			// TODO: Change to TryGetScreen
			Screen *GetScreen(uint32_t id);

			Atom *GetAtom(uint32_t id);
			Atom *CreateAtom(uint32_t id, const latin1 &name);
			bool TryGetAtom(const latin1 &name, Atom *&out);
			bool TryGetOrCreateAtom(const latin1 &name, Atom *&out);

			Colormap *GetColormap(uint32_t id);
			Colormap *CreateColormap(uint32_t id, Screen *screen, Visual *visual);
			Colormap *CopyColormap(const Colormap &copyFrom);
			Cursor *GetCursor(uint32_t id);
			Drawable *GetDrawable(uint32_t id);
			Font *GetFont(uint32_t id);
			Pixmap *GetPixmap(uint32_t id);
			Pixmap *CopyPixmap(const Pixmap &copyFrom);
			Window *GetWindow(uint32_t id);

			GraphicsContext *CreateGraphicsContext
			(
				uint32_t id, Drawable *drawable, const GraphicsContextOptions &options
			);

			Window *CreateWindow
			(
				uint32_t id,
				WindowClass class_,
				Window *parent,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);

			Visual *GetVisual(uint32_t id);

			InputFocusOption GetInputFocus();
			// TODO: X11 Result
			void SetInputFocus(const InputFocusOption &inputFocus);
			InputFocusFallback GetInputFocusFallback();
			void SetInputFocusFallback(InputFocusFallback inputFocusFallback);
		private:
			std::chrono::steady_clock::time_point mStartTime;

			detail::ExtensionManager mExtensionManager;
			detail::AtomManager mAtomManager;
			detail::ResourceManager mResourceManager;
			detail::VisualManager mVisualManager;
			detail::GlxFramebufferConfigManager mGlxFbConfigManager;

			std::vector<std::unique_ptr<Screen>> mScreens;

			InputFocusOption mInputFocus;
			InputFocusFallback mInputFocusFallback;

			std::unordered_set<Client*> mClients;

			SetupHandler mSetupHandler;
			std::unique_ptr<Protocol::RequestHandler> mRequestHandler;

			std::chrono::steady_clock::time_point Deserialize(const detail::Timestamp &timestamp);
			detail::Timestamp Serialize(const std::chrono::steady_clock::time_point &timePoint);

			std::unique_ptr<Protocol::Request> Deserialize(Client &client, const LowProtocol::RawRequest &request);
			std::unique_ptr<Protocol::Response> Deserialize(Client &client, const LowProtocol::RawResponsePtr &response);
			std::unique_ptr<Protocol::Reply> Deserialize(Client &client, const LowProtocol::RawReply &reply);
			std::unique_ptr<Protocol::Error> Deserialize(Client &client, const LowProtocol::RawError &error);
			std::unique_ptr<Protocol::Event> Deserialize(Client &client, const LowProtocol::RawEvent &event);

			std::unique_ptr<Protocol::Response> Deserialize
			(
				Client &client, const LowProtocol::RawResponsePtr &response,
				Protocol::MajorOpcode requestMajorOpcode, uint8_t requestMinorOpcode
			);

			std::unique_ptr<Protocol::Reply> Deserialize
			(
				Client &client, const LowProtocol::RawReply &reply,
				Protocol::MajorOpcode requestMajorOpcode, uint8_t requestMinorOpcode
			);

			Screen *ReadTrueScreen(LowProtocol::BlobReader &reader);
			std::unique_ptr<detail::VisualGroup> ReadTrueVisualGroup(LowProtocol::BlobReader &reader);
			Visual *ReadTrueVisual(uint8_t depth, LowProtocol::BlobReader &reader);
	};

	inline InputFocusOption Server::GetInputFocus()
	{
		return mInputFocus;
	}

	inline InputFocusFallback Server::GetInputFocusFallback()
	{
		return mInputFocusFallback;
	}
}

#endif
