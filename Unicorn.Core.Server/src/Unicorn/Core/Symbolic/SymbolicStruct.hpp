#ifndef Unicorn_Core_Symbolic_SymbolicStruct_hpp
#define Unicorn_Core_Symbolic_SymbolicStruct_hpp

#include <boost/container/map.hpp>

#include "SymbolRef.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	struct SymbolicStruct
	{
		boost::container::map<SymbolRef, SymbolicObject> Members;

		bool operator==(const SymbolicCanonical &rhs) const;
		bool operator!=(const SymbolicCanonical &rhs) const;
		bool operator<(const SymbolicCanonical &rhs) const;
		bool operator>(const SymbolicCanonical &rhs) const;
		bool operator<=(const SymbolicCanonical &rhs) const;
		bool operator>=(const SymbolicCanonical &rhs) const;
	};
}
}
}

#include "SymbolicObject.hpp"

#endif
