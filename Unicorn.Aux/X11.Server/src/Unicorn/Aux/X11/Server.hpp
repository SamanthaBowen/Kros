#ifndef Unicorn_Aux_X11_Server_hpp
#define Unicorn_Aux_X11_Server_hpp

#include <chrono>
#include <memory>
#include <unordered_set>

#include "SetupHandler.hpp"
#include "Screen.hpp"

#include "Protocol/RequestHandler.hpp"
#include "Protocol/Request.hpp"
#include "Protocol/Reply.hpp"
#include "Protocol/Error.hpp"
#include "Protocol/Event.hpp"

#include "Atoms/detail/AtomManager.hpp"
#include "Resources/detail/ResourceManager.hpp"
#include "Visuals/detail/VisualManager.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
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

			Atom *GetAtom(uint32_t id);
			Visual *GetVisual(uint32_t id);
		private:
			std::chrono::steady_clock::time_point mStartTime;

			detail::AtomManager mAtomManager;
			detail::ResourceManager mResourceManager;
			detail::VisualManager mVisualManager;
			std::vector<std::unique_ptr<Screen>> mScreens;

			std::unordered_set<Client*> mClients;

			SetupHandler mSetupHandler;
			std::unique_ptr<Protocol::RequestHandler> mRequestHandler;

			std::chrono::steady_clock::time_point Deserialize(const detail::Timestamp &timestamp);
			detail::Timestamp Serialize(const std::chrono::steady_clock::time_point &timePoint);

			std::unique_ptr<Protocol::Request> Deserialize(const Client &client, const LowProtocol::RawRequest &request);
			std::unique_ptr<Protocol::Reply> Deserialize(const Client &client, const LowProtocol::RawReply &reply);
			std::unique_ptr<Protocol::Error> Deserialize(const Client &client, const LowProtocol::RawError &error);
			std::unique_ptr<Protocol::Event> Deserialize(const Client &client, const LowProtocol::RawEvent &event);

			Screen *ReadTrueScreen(LowProtocol::BlobReader &reader);
			std::unique_ptr<detail::VisualGroup> ReadTrueVisualGroup(LowProtocol::BlobReader &reader);
			Visual *ReadTrueVisual(uint8_t depth, LowProtocol::BlobReader &reader);
	};
}
}
}

#endif
