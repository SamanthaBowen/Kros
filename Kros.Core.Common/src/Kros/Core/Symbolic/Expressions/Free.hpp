#ifndef Unicorn_Core_Symbolic_Expressions_Free_hpp
#define Unicorn_Core_Symbolic_Expressions_Free_hpp

#include <memory>
#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

#include "Expression.hpp"
#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	class Free final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &&stream, const Free &expression)
			{
				return stream << ExpressionType::Free << expression.mRemoteReference;
			}

			template <typename Stream>
			static std::shared_ptr<Free> deserialize(Stream &stream)
			{
				RemoteReference remoteReference;
				stream >> remoteReference;

				return std::make_shared<Free>(remoteReference);
			}

			Free() = delete;
			explicit Free(const RemoteReference &expression);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Free);

			virtual Utils::Text::utf8 ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual Utils::poly_any<Expression> Substituted
			(
				const Expression &oldExpression,
				const Expression &newExpression
			) const override;

			virtual bool PatternMatches
			(
				const Expression &expression,
				std::unordered_map<Symbol, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			const RemoteReference &GetRemoteReference() const;
		private:
			RemoteReference mRemoteReference;
	};

	inline const RemoteReference &Free::GetRemoteReference() const
	{
		return mRemoteReference;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Free_hpp_1
#include "Expressions.hpp"

#endif
