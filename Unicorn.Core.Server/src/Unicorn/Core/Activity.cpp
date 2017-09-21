#include "Activity.hpp"

using namespace std;
using namespace Unicorn::Core;

Activity::Activity(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	Domain(move(runtimes))
{
}

void Activity::Fork(const std::shared_ptr<Activity> &activity)
{
	// TODO: Lock

	// TODO: Don't set if will fail.
	activity->SetParentActivity(static_pointer_cast<Activity>(shared_from_this()));
	mForkedActivities.insert(activity);
	activity->Start();
	// TODO: Uninsert if Start will fail
}
