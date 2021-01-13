#include "Activity.hpp"

using namespace std;
using namespace boost::signals2;

using namespace Unicorn::Core;

Activity::ActivityInfo::ActivityInfo(scoped_connection &&stoppedConnection) :
	StoppedConnection(move(stoppedConnection))
{
}

Activity::Activity(unordered_set<shared_ptr<Runtime>> &&primaryRuntimes) :
	Domain(move(primaryRuntimes))
{
	AddStoppingHandler(std::bind(&Activity::HandleStopping, this));
}

void Activity::Fork(std::shared_ptr<Activity> activity)
{
	scoped_lock lk { mCurrentStatusMutex };

	if (!(mCurrentStatus == Status::Starting || mCurrentStatus == Status::Started))
		throw logic_error("Activity must be running (and not in the middle of stopping) in order to Fork other Activities.");

	{
		scoped_lock lk { mForkedActivitiesMutex };

		if (mForkedActivityInfos.count(activity) <= 0)
			mForkedActivityInfos.emplace(activity, ActivityInfo(activity->AddStoppedHandler(std::bind(&Activity::HandleForkedActivityStopped, this, activity))));
		else
			throw logic_error("Activity already forked.");
	}

	try
	{
		activity->Start(static_pointer_cast<Activity>(shared_from_this()));
	}
	catch (...)
	{
		activity->Stop();
		throw;
	}
}

void Activity::HandleStopping()
{
	std::vector<shared_ptr<Activity>> activitiesToStop;

	{
		scoped_lock lk { mForkedActivitiesMutex };

		activitiesToStop.reserve(mForkedActivityInfos.size());

		for (auto &&forkedActivityPair : mForkedActivityInfos)
			activitiesToStop.push_back(forkedActivityPair.first);
	}

	for (auto &&forkedActivity : activitiesToStop)
		forkedActivity->Stop();
}

void Activity::HandleForkedActivityStopped(shared_ptr<Activity> activity)
{
	scoped_lock lk { mForkedActivitiesMutex };

	mForkedActivityInfos.erase(activity);
}
