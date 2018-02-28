#include "detail/DefinitionMacros.hpp"
#include "Standard.Boxes.hpp"

using namespace std;
using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard, Boxes, "Boxes");

DEFINE_MEMBER(Standard::Boxes, Mutating, "mutating");
	DEFINE_MEMBER(Standard::Boxes::Mutating, Get, "get");

DEFINE_MEMBER(Standard::Boxes, Out, "out");
	DEFINE_MEMBER(Standard::Boxes::Out, Set, "set");

DEFINE_MEMBER(Standard::Boxes, Mutable, "mutable");

DEFINE_MEMBER(Standard::Boxes, Intersection, "intersection");
DEFINE_MEMBER(Standard::Boxes, Union, "union");
DEFINE_MEMBER(Standard::Boxes, Nothing, "nothing");

DEFINE_MEMBER(Standard::Boxes, Nullable, "nullable");
DEFINE_MEMBER(Standard::Boxes, Optional, "optional");
