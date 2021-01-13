#ifndef Kros_Core_Symbolic_detail_SymbolicCanonical_hpp
#define Kros_Core_Symbolic_detail_SymbolicCanonical_hpp

#include "Kros/Core/Symbolic/Namespace.hpp"

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	struct SymbolicCanonical
	{
		Namespace Class;
		std::unique_ptr<SymbolicObject> Argument;

		SymbolicCanonical(const SymbolicCanonical &other) :
			Class(other.Class),
			Argument(std::make_unique<SymbolicObject>(*other.Argument))
		{
		}

		SymbolicCanonical(SymbolicCanonical &&other) :
			Class(other.Class),
			Argument(std::move(other.Argument))
		{
		}

		SymbolicCanonical(Namespace class_, const SymbolicObject &argument);

		SymbolicCanonical &operator =(const SymbolicCanonical &rhs);
		SymbolicCanonical &operator =(SymbolicCanonical &&rhs);

		bool operator==(const SymbolicCanonical &rhs) const;
		bool operator!=(const SymbolicCanonical &rhs) const;
		bool operator<(const SymbolicCanonical &rhs) const;
		bool operator>(const SymbolicCanonical &rhs) const;
		bool operator<=(const SymbolicCanonical &rhs) const;
		bool operator>=(const SymbolicCanonical &rhs) const;

		size_t hash_code() const;
	};
}
}
}

#include "SymbolicObject.hpp"

namespace std
{
	template <>
	struct hash<Kros::Core::Symbolic::SymbolicCanonical>
	{
		size_t operator()(const Kros::Core::Symbolic::SymbolicCanonical &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
