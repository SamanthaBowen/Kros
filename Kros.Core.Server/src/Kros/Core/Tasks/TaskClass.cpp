#include "TaskClass.hpp"

#include <Kros/Utils/Casts.hpp>

#include "Task.hpp"
#include "Activity.hpp"
#include "Service.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	OpaqueClass&& ValidateTaskClass(OpaqueClass&& val)
	{
		if (val.SubtypeOf(Task::symbolic_type()))
			return std::move(val);
		else
			throw bad_cast();
	}

	template <typename T>
	TaskClass&& ValidateTaskClass(TaskClass&& val)
	{
		if (!val.SubtypeOf(T::symbolic_type()))
			throw bad_cast();
		
		if (!val.GetIntentType().Class.SubtypeOf(T::Intent::GetBaseClass()))
			throw bad_cast();

		return std::move(val);
	}
}

TaskClass::TaskClass(OpaqueClass value) :
	mValue(ValidateTaskClass(move(value))),
	mIntentType(object_cast<IntentClass>(ThisContext::Evaluate(Access { Literal { Object(mValue) }, symbols::TaskClass::IntentType::symbol() })))
{
}

bool TaskClass::SubtypeOf(const ConceptClass& type)
{
	return mValue.SubtypeOf(type);
}

bool TaskClass::SubtypeOf(const OpaqueClass& type)
{
	return mValue.SubtypeOf(type);
}

bool TaskClass::SubtypeOf(const TaskClass& type)
{
	return mValue.SubtypeOf(type.mValue);
}

ActivityClass::ActivityClass(TaskClass value) :
	mValue(ValidateTaskClass<Activity>(move(value)))
{
}

ServiceClass::ServiceClass(TaskClass value) :
	mValue(ValidateTaskClass<Service>(move(value)))
{
}

const IntentType& TaskClass::GetIntentType() const
{
	return mIntentType;
}

shared_ptr<Task> TaskClass::Launch(Intent intent)
{
	return checked_dynamic_pointer_cast<Task>(mValue.CreateInstance(move(intent)));
}
