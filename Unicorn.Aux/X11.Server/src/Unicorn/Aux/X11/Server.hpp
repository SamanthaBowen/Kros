#ifndef Unicorn_Aux_X11_Server_hpp
#define Unicorn_Aux_X11_Server_hpp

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

namespace Unicorn::Aux::X11
{
	class Client;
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

	using InputFocusedWindowOption =
		detail::Option<Window*, InputFocusFallback>;

	class Server
	{
		friend X11::Client;
		friend X11::TrueServer;
		friend X11::TimedPoint;
		friend Protocol::SetupResponse;

		public:
			Server();
			~Server();

			Client *AddClient(int fd);

			const detail::ExtensionManager &GetExtensionManager();
			bool TryGetExtension(const latin1 &name, Extension *&out);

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

			Window *GetInputFocusedWindow();
			// TODO: X11 Result
			void SetInputFocusedWindow(const InputFocusedWindowOption &inputFocusedWindow);
			InputFocusFallback GetInputFocusFallback();
			void SetInputFocusFallback(InputFocusFallback inputFocusFallback);
		private:
			std::chrono::steady_clock::time_point mStartTime;

			detail::ExtensionManager mExtensionManager;
			detail::AtomManager mAtomManager;
			detail::ResourceManager mResourceManager;
			detail::VisualManager mVisualManager;
			std::vector<std::unique_ptr<Screen>> mScreens;

			Window *mInputFocusedWindow;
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

			std::unique_ptr<Protocol::Response> Deserialize(Client &client, const LowProtocol::RawResponsePtr &response, Protocol::MajorOpcode majorOpcode);
			std::unique_ptr<Protocol::Reply> Deserialize(Client &client, const LowProtocol::RawReply &reply, Protocol::MajorOpcode majorOpcode);

			Screen *ReadTrueScreen(LowProtocol::BlobReader &reader);
			std::unique_ptr<detail::VisualGroup> ReadTrueVisualGroup(LowProtocol::BlobReader &reader);
			Visual *ReadTrueVisual(uint8_t depth, LowProtocol::BlobReader &reader);
	};

	inline Window *Server::GetInputFocusedWindow()
	{
		return mInputFocusedWindow;
	}

	inline InputFocusFallback Server::GetInputFocusFallback()
	{
		return mInputFocusFallback;
	}
}

#endif
