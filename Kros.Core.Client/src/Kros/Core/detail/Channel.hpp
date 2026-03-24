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

#ifndef Kros_Core_detail_Channel_hpp
#define Kros_Core_detail_Channel_hpp

#include <functional>
#include <memory>
#include <boost/signals2/connection.hpp>

#include <Kros/Core/Runtimes/Native/detail/Channels.hpp>
#include <Kros/Core/Symbolic/Interface.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/Object.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>

#include "Kros/Core/Contexts/Context.hpp"

namespace Kros::Core::detail
{
	class Channel
	{
		public:
			struct Event
			{
				Native::detail::EventType Type;
				std::vector<uint8_t> Data;
			};

			Channel();
			~Channel();

			Channel Clone();

			std::shared_ptr<Context> GetContext();
			// TODO: void SetContext(const std::shared_ptr<Context>& context);

			Event ReadEvent();

			//! \brief Cancels the current ReadEvent operation in a thread-safe way.
			void CancelReadEvent();

			std::unique_ptr<const InterfaceDefinition> TryGetInterfaceDefinition(const Interface& interface);
			OpaqueId GetOpaqueClassOpaqueId();
			OpaqueClass GetOpaqueClass(OpaqueId id);
			void ReleaseOpaqueStub(OpaqueId id);
			void ReleaseOpaqueAccess(OpaqueId id);
			Object Invoke(OpaqueId opaqueProcFuncId, Object argument);
			OpaqueAccess CreateRuntimeOpaqueProcFunc();
			void NameAppInstanceOpaqueProcFunc(OpaqueId opaqueProcFuncId, Symbol symbol);
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;

			Channel(int fd);
			void Close();
	};
}

#endif
