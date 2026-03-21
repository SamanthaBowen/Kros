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
