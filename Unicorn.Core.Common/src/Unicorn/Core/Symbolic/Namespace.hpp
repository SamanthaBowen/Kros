#ifndef Unicorn_Core_Symbolic_SymbolicNamespace_hpp
#define Unicorn_Core_Symbolic_SymbolicNamespace_hpp

#include <Unicorn/Utils/poly.hpp>

#include "Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicNamespace
	{

		public:
			explicit SymbolicNamespace(Expressions::Expression &&uniqueExpression);
			explicit SymbolicNamespace(std::unique_ptr<Expressions::Expression> &&uniqueExpression);
			explicit SymbolicNamespace(const std::shared_ptr<Expressions::Expression> &uniqueExpression);

			// Implicit Conversions
			SymbolicNamespace(const std::type_info &typeInfo);
			SymbolicNamespace(std::type_index typeIndex);

			bool operator==(const SymbolicNamespace &rhs) const;
			bool operator!=(const SymbolicNamespace &rhs) const;
			bool operator<(const SymbolicNamespace &rhs) const;
			bool operator>(const SymbolicNamespace &rhs) const;
			bool operator<=(const SymbolicNamespace &rhs) const;
			bool operator>=(const SymbolicNamespace &rhs) const;

			size_t hash_code() const;

			const Expressions::Expression &GetUniqueExpression() const;
		private:
			static std::unordered_map<std::type_index, std::unique_ptr<Expressions::Expression>(*)()> sMappingFunctions;

			static std::unique_ptr<Expressions::Expression> Express(std::type_index typeIndex);

			Utils::poly<Expressions::Expression> mUniqueExpression;
	};

	inline SymbolicNamespace::SymbolicNamespace(Expressions::Expression &&uniqueExpression) :
		mUniqueExpression(std::move(uniqueExpression))
	{
	}

	inline SymbolicNamespace::SymbolicNamespace(std::unique_ptr<Expressions::Expression> &&uniqueExpression) :
		mUniqueExpression(std::move(uniqueExpression))
	{
	}

	inline SymbolicNamespace::SymbolicNamespace(const std::shared_ptr<Expressions::Expression> &uniqueExpression) :
		mUniqueExpression(*uniqueExpression)
	{
	}

	inline SymbolicNamespace::SymbolicNamespace(const std::type_info &typeInfo) :
		SymbolicNamespace(std::type_index(typeInfo))
	{
	}

	inline bool SymbolicNamespace::operator==(const SymbolicNamespace &rhs) const
	{
		return mUniqueExpression == rhs.mUniqueExpression;
	}

	inline bool SymbolicNamespace::operator!=(const SymbolicNamespace &rhs) const
	{
		return mUniqueExpression != rhs.mUniqueExpression;
	}

	inline bool SymbolicNamespace::operator<(const SymbolicNamespace &rhs) const
	{
		return mUniqueExpression < rhs.mUniqueExpression;
	}

	inline bool SymbolicNamespace::operator>(const SymbolicNamespace &rhs) const
	{
		return mUniqueExpression > rhs.mUniqueExpression;
	}

	inline bool SymbolicNamespace::operator<=(const SymbolicNamespace &rhs) const
	{
		return mUniqueExpression <= rhs.mUniqueExpression;
	}

	inline bool SymbolicNamespace::operator>=(const SymbolicNamespace &rhs) const
	{
		return mUniqueExpression >= rhs.mUniqueExpression;
	}

	inline size_t SymbolicNamespace::hash_code() const
	{
		return mUniqueExpression->hash_code();
	}

	inline const Expressions::Expression &SymbolicNamespace::GetUniqueExpression() const
	{
		return *mUniqueExpression;
	}
}
}
}

namespace std
{
	template <>
	struct hash<Unicorn::Core::Symbolic::SymbolicNamespace>
	{
		size_t operator()(const Unicorn::Core::Symbolic::SymbolicNamespace &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
