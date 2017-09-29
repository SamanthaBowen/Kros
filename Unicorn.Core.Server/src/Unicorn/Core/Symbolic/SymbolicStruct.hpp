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

		SymbolicStruct(boost::container::map<SymbolRef, SymbolicObject> &&members);

		bool operator==(const SymbolicStruct &rhs) const;
		bool operator!=(const SymbolicStruct &rhs) const;
		bool operator<(const SymbolicStruct &rhs) const;
		bool operator>(const SymbolicStruct &rhs) const;
		bool operator<=(const SymbolicStruct &rhs) const;
		bool operator>=(const SymbolicStruct &rhs) const;

		size_t hash_code() const;
	};
}
}
}

#include "SymbolicObject.hpp"

#endif
