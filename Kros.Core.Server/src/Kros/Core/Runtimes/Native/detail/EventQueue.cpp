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

#include "EventQueue.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::Native::detail;

void EventQueue::QueueInterfaceDefined(const InterfaceDefinition& interfaceDefinition)
{
	Queue(EventInterfaceDefined { make_unique<InterfaceDefinition>(interfaceDefinition) });
}

void EventQueue::QueueDelegatedEvaluation(shared_ptr<DelegatedEvaluation> delegatedEvaluation)
{
	Queue(EventDelegatedEvaluation { move(delegatedEvaluation) });
}

void EventQueue::QueueEventRuntimeProvidedOpaqueReleased(OpaqueId opaqueId)
{
	Queue(EventRuntimeProvidedOpaqueReleased { opaqueId });
}

void EventQueue::Queue(Event event)
{
	mQueue.push(move(event));
}

EventQueue::Event EventQueue::Dequeue()
{
	auto queueMutableView = mQueue.make_mutable_view();

	Event event = move(queueMutableView.front());
	mQueue.pop();
	return event;
}
