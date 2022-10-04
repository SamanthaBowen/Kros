#ifndef Kros_Core_Symbolic_Expressions_Access_hpp
#define Kros_Core_Symbolic_Expressions_Access_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"

namespace Kros::Core
{
	struct Expression;
}

namespace Kros::Core::Expressions
{
	struct Access
	{
		static FiatDataClass SymbolicType;

		Utils::value_ptr<Expression> Container;
		Symbol Field;

		bool operator ==(const Access& rhs) const;
		bool operator !=(const Access& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline bool Access::operator ==(const Access& rhs) const
	{
		return
			(Container == rhs.Container) and
			(Field == rhs.Field);
	}

	inline bool Access::operator !=(const Access& rhs) const
	{
		return !(*this == rhs);
	}
};

#include "Kros/Core/Symbolic/Expression.hpp"

namespace Kros::Core::Expressions
{
	inline size_t Access::hash_code() const
	{
		return Utils::combined_hash(Container, Field);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::Access>
	{
		inline size_t operator ()(const Kros::Core::Expressions::Access& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
