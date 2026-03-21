#include "Session.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/detail/ContextScope.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Intents;

Symbol Session::symbol()
{
	return symbols::Session::symbol();
}

OpaqueClass Session::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Session>();

	return gSymbolicType;
}

Session::Session(ActivateSessionIntent intent) :
	Opaque(symbolic_type()),
	Service(move(intent))
{
}

shared_ptr<Activity> Session::Launch(ActivityIntent intent)
{
	ContextScope ctx { dynamic_pointer_cast<Session>(shared_from_this()) };

	auto taskClasses = GetDomain()->GetTaskClasses();

	for (const auto& taskClass : taskClasses)
	{
		cout << "Task Class found." << endl;
		if (taskClass.SubtypeOf(Activity::symbolic_type()))
		{
			const auto& activityClass = ActivityClass(taskClass);

			if (intent.Is(activityClass.GetIntentType()))
				return activityClass.Launch(move(intent));
		}
	}

	throw logic_error("No Activity Class supports the Intent type.");
}
