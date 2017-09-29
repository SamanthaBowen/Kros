#ifndef Unicorn_Core_Symbolic_SymbolicType_hpp
#define Unicorn_Core_Symbolic_SymbolicType_hpp

#include <Unicorn/Utils/poly.hpp>

#include "Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicType
	{
		private:
			Utils::poly<Expressions::Expression> mUniqueExpression;
		public:
			SymbolicType(std::unique_ptr<Expressions::Expression> &&uniqueExpression);
			SymbolicType(const std::shared_ptr<Expressions::Expression> &uniqueExpression);

			// Implicit Conversions
			SymbolicType(const std::type_info &typeInfo);
			SymbolicType(std::type_index typeIndex);

			bool operator==(const SymbolicType &rhs) const;
			bool operator!=(const SymbolicType &rhs) const;
			bool operator<(const SymbolicType &rhs) const;
			bool operator>(const SymbolicType &rhs) const;
			bool operator<=(const SymbolicType &rhs) const;
			bool operator>=(const SymbolicType &rhs) const;

			size_t hash_code() const;

			inline const Expressions::Expression &GetUniqueExpression() const
			{
				return *mUniqueExpression;
			}
	};

	inline SymbolicType::SymbolicType(std::unique_ptr<Expressions::Expression> &&uniqueExpression) :
		mUniqueExpression(std::move(uniqueExpression))
	{
	}

	inline SymbolicType::SymbolicType(const std::shared_ptr<Expressions::Expression> &uniqueExpression) :
		mUniqueExpression(*uniqueExpression)
	{
	}

	inline SymbolicType::SymbolicType(const std::type_info &typeInfo) :
		SymbolicType(std::type_index(typeInfo))
	{
	}

	inline bool SymbolicType::operator==(const SymbolicType &rhs) const
	{
		return mUniqueExpression == rhs.mUniqueExpression;
	}

	inline bool SymbolicType::operator!=(const SymbolicType &rhs) const
	{
		return mUniqueExpression != rhs.mUniqueExpression;
	}

	inline bool SymbolicType::operator<(const SymbolicType &rhs) const
	{
		return mUniqueExpression < rhs.mUniqueExpression;
	}

	inline bool SymbolicType::operator>(const SymbolicType &rhs) const
	{
		return mUniqueExpression > rhs.mUniqueExpression;
	}

	inline bool SymbolicType::operator<=(const SymbolicType &rhs) const
	{
		return mUniqueExpression <= rhs.mUniqueExpression;
	}

	inline bool SymbolicType::operator>=(const SymbolicType &rhs) const
	{
		return mUniqueExpression >= rhs.mUniqueExpression;
	}

	inline size_t SymbolicType::hash_code() const
	{
		return mUniqueExpression->hash_code();
	}
}
}
}

namespace std
{
	template <>
	struct hash<Unicorn::Core::Symbolic::SymbolicType>
	{
		size_t operator()(const Unicorn::Core::Symbolic::SymbolicType &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
