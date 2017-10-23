#ifndef Unicorn_Core_Symbolic_detail_SymbolicStruct_hpp
#define Unicorn_Core_Symbolic_detail_SymbolicStruct_hpp

#include <boost/container/map.hpp>

#include "../Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	struct SymbolicStruct
	{
		boost::container::map<Symbol, SymbolicObject> Members;

		SymbolicStruct();
		explicit SymbolicStruct(boost::container::map<Symbol, SymbolicObject> &&members);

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
