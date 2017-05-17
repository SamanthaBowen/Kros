#include <memory>
#include "Invoke.hpp"

using namespace Unicorn::Core::Expressive;

Invoke::Invoke(const Expression &procedure) :
	mProcedure(procedure.clone_shared())
{
}

Invoke::Invoke(Expression &&procedure) :
	mProcedure(procedure.move_clone_shared())
{
}

bool Invoke::equals(const Expression &other) const
{
	if (ExpressionType::Invoke == other.GetType())
	{
		const Invoke &otherInvoke = static_cast<const Invoke &>(other);

		return mProcedure->equals(*otherInvoke.mProcedure);
	}
}

DEFINE_CLONE_OVERRIDES(Expression, Invoke);

std::string Invoke::ToString() const
{
	return mProcedure->ToString() + "!";
}

Expression::ExpressionType Invoke::GetType() const
{
	return ExpressionType::Invoke;
}
