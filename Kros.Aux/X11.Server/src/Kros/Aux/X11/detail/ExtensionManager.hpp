#ifndef Unicorn_Aux_X11_detail_ExtensionManager_hpp
#define Unicorn_Aux_X11_detail_ExtensionManager_hpp

#include <memory>
#include <unordered_map>

#include "../latin1.hpp"
#include "../Extension.hpp"

namespace Unicorn::Aux::X11
{
	class Server;

	namespace detail
	{
		class ExtensionManager
		{
			friend X11::Server;

			private:
				std::unordered_map<latin1, std::unique_ptr<Extension>> mExtensionsByName;
			public:
				Extension *BigRequests;
				Extension *GenericEvents;
				Extension *Keyboard;
				Extension *Glx;

				bool TryGetExtension(const latin1 &name, Extension *&out) const;
			private:
				ExtensionManager();
				Extension *CreateExtension(latin1 name);
				void AddExtension(std::unique_ptr<Extension> extension);
		};
	}
}

#endif
