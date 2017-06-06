#include "Invoke.hpp"

#include <memory>
#include "Utils/combined_hash.hpp"


using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic::Expressions;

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
	else
		return false;
}

size_t Invoke::hash_code() const
{
	return combined_hash(ExpressionType::Invoke, *mProcedure);
}

DEFINE_CLONE_OVERRIDES(Expression, Invoke);

string Invoke::ToString() const
{
	return mProcedure->ToString() + "!";
}

Expression::ExpressionType Invoke::GetType() const
{
	return ExpressionType::Invoke;
}
