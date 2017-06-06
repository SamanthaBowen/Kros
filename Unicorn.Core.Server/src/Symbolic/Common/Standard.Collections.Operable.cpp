#include "../../Symbolic/Common/Standard.Collections.Operable.hpp"

#include "../../Symbolic/Common/detail/DefinitionMacros.hpp"

using namespace std;

using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard::Collections, Operable, "Operable");

DEFINE_MEMBER(Standard::Collections::Operable, OperableCollection, "operablecollection");

DEFINE_MEMBER(Standard::Collections::Operable, OperableList, "operablelist");
	DEFINE_MEMBER(Standard::Collections::Operable::OperableList, Insert, "Insert");
	DEFINE_MEMBER(Standard::Collections::Operable::OperableList, RemoveAt, "RemoveAt");

DEFINE_MEMBER(Standard::Collections::Operable, OperableSet, "operableset");
	DEFINE_MEMBER(Standard::Collections::Operable::OperableSet, Add, "Add");
	DEFINE_MEMBER(Standard::Collections::Operable::OperableSet, Remove, "Remove");

DEFINE_MEMBER(Standard::Collections::Operable, OperableMap, "operablemap");
	DEFINE_MEMBER(Standard::Collections::Operable::OperableMap, RemoveAt, "RemoveAt");

DEFINE_MEMBER(Standard::Collections::Operable, Queue, "queue");
	DEFINE_MEMBER(Standard::Collections::Operable::Queue, Front, "Front");
	DEFINE_MEMBER(Standard::Collections::Operable::Queue, Enqueue, "Enqueue");
	DEFINE_MEMBER(Standard::Collections::Operable::Queue, Dequeue, "Dequeue");

DEFINE_MEMBER(Standard::Collections::Operable, Stack, "stack");
	DEFINE_MEMBER(Standard::Collections::Operable::Stack, Top, "Top");
	DEFINE_MEMBER(Standard::Collections::Operable::Stack, Push, "Push");
	DEFINE_MEMBER(Standard::Collections::Operable::Stack, Pop, "Pop");

DEFINE_MEMBER(Standard::Collections::Operable, Deque, "deque");
	DEFINE_MEMBER(Standard::Collections::Operable::Deque, Front, "Front");
	DEFINE_MEMBER(Standard::Collections::Operable::Deque, Back, "Back");
	DEFINE_MEMBER(Standard::Collections::Operable::Deque, PushFront, "PushFront");
	DEFINE_MEMBER(Standard::Collections::Operable::Deque, PushBack, "PushBack");
	DEFINE_MEMBER(Standard::Collections::Operable::Deque, PopFront, "PopFront");
	DEFINE_MEMBER(Standard::Collections::Operable::Deque, PopBack, "PopBack");
