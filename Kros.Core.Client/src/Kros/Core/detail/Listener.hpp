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

#ifndef Kros_Core_detail_Listener_hpp
#define Kros_Core_detail_Listener_hpp

#include <memory>
#include <boost/signals2/connection.hpp>

#include <Kros/Core/Contexts/DelegatedEvaluation.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>

namespace Kros::Core::detail
{
	class Listener
	{
		public:
			boost::signals2::scoped_connection SubscribeInterfaceDefined
			(std::function<void(std::unique_ptr<const InterfaceDefinition>&&)> handler);

			boost::signals2::scoped_connection SubscribeDelegatedEvaluation
			(std::function<void(std::shared_ptr<DelegatedEvaluation>&&)> handler);

			boost::signals2::scoped_connection SubscribeRuntimeProvidedOpaqueReleased
			(std::function<void(OpaqueId)> handler);

			Listener();
			~Listener();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
	};
}

#endif
