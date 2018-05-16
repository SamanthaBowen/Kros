#ifndef Unicorn_Core_Symbolic_Expressions_Literal_hpp
#define Unicorn_Core_Symbolic_Expressions_Literal_hpp

#include <memory>

#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

#include "Expression.hpp"
#include "Unicorn/Core/Symbolic/detail/SymbolicObject.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
		namespace Expressions
		{
			class Literal final :
				public Expression
			{
				private:
					template <typename Stream>
					static Stream &serialize(Stream &&stream, const Literal &expression);
				public:
					template <typename Stream>
					friend Stream &operator <<(Stream &&stream, const Literal &expression)
					{
						return serialize(std::forward<Stream>(stream), expression);
					}

					template <typename Stream>
					static std::shared_ptr<Literal> deserialize(Stream &&stream);

					Literal() = delete;

					template <typename T>
					explicit Literal(T &&value);

					template <typename T>
					explicit Literal(const T &value, const std::shared_ptr<Core::Context> &context);

					template <typename T>
					explicit Literal(T &&value, const std::shared_ptr<Core::Context> &context);

					virtual bool equals(const Expression &other) const override;
					virtual bool less_than(const Expression &other) const override;
					virtual std::size_t hash_code() const override;

					DECLARE_CLONE_OVERRIDES(Expression, Literal);

					virtual Utils::Text::utf8 ToString() const override;
					virtual ExpressionType GetType() const override;

					virtual Utils::poly_any<Expression> Substituted
					(
						const Expression &oldExpression,
						const Expression &newExpression
					) const override final;

					virtual bool PatternMatches
					(
						const Expression &expression,
						std::unordered_map<Symbol, std::shared_ptr<const Expression>> &placeholderValues
					) const override final;

					template <typename T = SymbolicObject>
					T GetValue() const;
				private:
					SymbolicObject mObject;
			};
		}
	}
}
}

#define Unicorn_Core_Symbolic_Expressions_Literal_hpp_1
#include "Expressions.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	template <typename Stream>
	Stream &Literal::serialize(Stream &&stream, const Literal &expression)
	{
		return (stream << ExpressionType::Literal << expression.mObject);
	}

	template <typename Stream>
	std::shared_ptr<Literal> Literal::deserialize(Stream &&stream)
	{
		SymbolicObject object = std::monostate();

		stream >> object;
		return std::make_shared<Literal>(object);
	}

	template <typename T>
	Literal::Literal(T &&value) :
		mObject(std::move(value))
	{
	}

	template <typename T>
	T Literal::GetValue() const
	{
		return mObject.Get<T>();
	}
}
}
}
}

#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

#endif
