#ifndef Unicorn_Core_Invoke_hpp
#define Unicorn_Core_Invoke_hpp

#include <memory>
#include "Utils/Macros/CloneableMacros.hpp"

#include "Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
	class Invoke :
		public Expression
	{
		public:
			Invoke() = delete;
			Invoke(const Expression &procedure);
			Invoke(Expression &&procedure);

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Invoke);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;
		private:
			std::shared_ptr<const Expression> mProcedure;
	};
}
}
}

#endif
