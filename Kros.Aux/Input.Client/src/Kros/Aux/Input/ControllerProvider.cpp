#include "ControllerProvider.hpp"

using namespace std;
using namespace Kros::Aux::Input;

vector<shared_ptr<Controller>> ControllerProvider::GetControllers() const
{
	return vector<shared_ptr<Controller>>(mControllers.begin(), mControllers.end());
}

void ControllerProvider::AddController(shared_ptr<Controller> controller)
{
	if (!mControllers.contains(controller))
	{
		mControllers.insert(controller);
		mControllerAdded(controller);
	}
}

void ControllerProvider::RemoveController(const shared_ptr<Controller>& controller)
{
	if (mControllers.erase(controller))
		mControllerRemoved(controller);
}
