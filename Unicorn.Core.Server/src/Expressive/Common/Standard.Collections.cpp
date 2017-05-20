#include "Standard.Collections.hpp"

using namespace std;

using namespace Unicorn::Core::Expressive;
using namespace Unicorn::Core::Expressive::Common;

const shared_ptr<Symbol> Standard::Collections::symbol = Standard::symbol->CreateSubsymbol("Collections");

const shared_ptr<Symbol> Standard::Collections::Collection::symbol =
	Standard::Collections::symbol->CreateSubsymbol("collection");
const shared_ptr<Symbol> Standard::Collections::Collection::Count::symbol =
	Standard::Collections::Collection::symbol->CreateSubsymbol("Count");

const shared_ptr<Symbol> Standard::Collections::List::symbol =
	Standard::Collections::symbol->CreateSubsymbol("list");

const shared_ptr<Symbol> Standard::Collections::Set::symbol =
	Standard::Collections::symbol->CreateSubsymbol("set");
