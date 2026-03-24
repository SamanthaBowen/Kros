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

#ifndef Kros_Core_Runtimes_Native_detail_EventQueue_hpp
#define Kros_Core_Runtimes_Native_detail_EventQueue_hpp

#include <memory>
#include <Kros/Utils/Threadsafe/threadsafe_queue.hpp>

#include <Kros/Core/Contexts/DelegatedEvaluation.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProc.hpp>

namespace Kros::Core::Native::detail
{
	class EventQueue
	{
		public:
			struct EventInterfaceDefined
			{
				std::unique_ptr<const InterfaceDefinition> InterfaceDefinition;
			};

			struct EventDelegatedEvaluation
			{
				std::shared_ptr<DelegatedEvaluation> DelegatedEvaluation;
			};

			struct EventRuntimeProvidedOpaqueReleased
			{
				OpaqueId OpaqueId;
			};

			using Event = std::variant<EventInterfaceDefined, EventDelegatedEvaluation, EventRuntimeProvidedOpaqueReleased>;

			// TODO: Are all Events just forced Context changes?
			void QueueInterfaceDefined(const InterfaceDefinition& interfaceDefinition);
			void QueueDelegatedEvaluation(std::shared_ptr<DelegatedEvaluation> delegatedEvaluation);
			void QueueEventRuntimeProvidedOpaqueReleased(OpaqueId opaqueId);

			Event Dequeue();
		private:
			// TODO: Resizable MPSC Queue.
			Utils::Threadsafe::threadsafe_queue<Event> mQueue;

			void Queue(Event event);
	};
}

#endif
