#ifndef Unicorn_Core_Symbolic_InstanceWithCanonical_hpp
#define Unicorn_Core_Symbolic_InstanceWithCanonical_hpp

#include "SymbolicType.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	struct SymbolicCanonical
	{
		SymbolicType Class;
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

		SymbolicCanonical(SymbolicType class_, const SymbolicObject &argument);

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
	struct hash<Unicorn::Core::Symbolic::SymbolicCanonical>
	{
		size_t operator()(const Unicorn::Core::Symbolic::SymbolicCanonical &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
