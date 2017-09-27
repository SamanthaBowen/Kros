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

		auto begin() const
		{
			return Members.begin();
		}

		auto end() const
		{
			return Members.end();
		}
	};
}
}
}

#include "SymbolicObject.hpp"

#endif
