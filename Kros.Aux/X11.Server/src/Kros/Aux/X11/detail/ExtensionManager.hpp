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

#ifndef Kros_Aux_X11_detail_ExtensionManager_hpp
#define Kros_Aux_X11_detail_ExtensionManager_hpp

#include <memory>
#include <unordered_map>

#include "../latin1.hpp"
#include "../Extension.hpp"

namespace Kros::Aux::X11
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
