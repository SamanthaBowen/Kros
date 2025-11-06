// HACK: Include outside of include guard to get around compile errors.
#include "Expression.hpp"

#ifndef Kros_Core_Symbolic_Lambda_hpp
#define Kros_Core_Symbolic_Lambda_hpp

namespace Kros::Core
{
	struct Lambda
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const Lambda& rhs)
		{
			return lhs << rhs.to_string();
		}

		static FiatDataClass symbolic_type();

		Expression Body;

		Lambda(Expression body);
		Lambda(Expressions::Placeholder parameter, Expression body);

		bool operator ==(const Lambda& rhs) const;
		bool operator !=(const Lambda& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;

		Expression Substitute(Expression argument) const&;
		Expression Substitute(Expression argument) &&;
	};
}

#include "Standard/Functions.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Lambda> :
		GeneratedDataClassSymbolicTraits
		<
			Lambda,
			SymbolicTypeExportTraits<Standard::Lambda::symbol>,
			SymbolicTypeImportTraits<Standard::Lambda::value>,
			SymbolicCanonicalFieldTraits<Standard::Lambda::Body::symbol, &Lambda::Body>
		>
	{
	};
	
	inline bool Lambda::operator ==(const Lambda& rhs) const
	{
		return Body == rhs.Body;
	}
	
	inline bool Lambda::operator !=(const Lambda& rhs) const
	{
		return Body != rhs.Body;
	}

	inline size_t Lambda::hash_code() const
	{
		return std::hash<Expression>()(Body);
	}
};

namespace std
{
	template <>
	struct hash<Kros::Core::Lambda>
	{
		inline size_t operator ()(const Kros::Core::Lambda& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
