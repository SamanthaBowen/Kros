#include "MasterOgreFrameListener.hpp"

using namespace std;
using namespace Ogre;
using namespace Unicorn::Xr::Widgets::Features::Sources::detail;

MasterOgreFrameListener MasterOgreFrameListener::Instance;

MasterOgreFrameListener::MasterOgreFrameListener() :
	mListening(false)
{
}

void MasterOgreFrameListener::UpdateListeners()
{
	for (auto listener : mAddedListeners)
		mListeners.insert(listener);

	mAddedListeners.clear();

	for (auto listener : mRemovedListeners)
		mListeners.erase(listener);

	mRemovedListeners.clear();

	if (mListeners.size() == 0 && mListening)
	{
		mListening = false;
		Ogre::Root::getSingleton().removeFrameListener(this);
	}
}

void MasterOgreFrameListener::AddListener(Ogre::FrameListener *listener)
{
	mAddedListeners.insert(listener);

	if (!mListening)
	{
		mListening = true;
		Ogre::Root::getSingleton().addFrameListener(this);
	}
}

void MasterOgreFrameListener::RemoveListener(Ogre::FrameListener *listener)
{
	mRemovedListeners.insert(listener);
}

bool MasterOgreFrameListener::frameStarted(const Ogre::FrameEvent& evt)
{
	UpdateListeners();

	for (auto listener : mListeners)
	{
		if (!listener->frameStarted(evt))
			return false;
	}

	return true;
}

bool MasterOgreFrameListener::frameRenderingQueued(const FrameEvent& evt)
{
	UpdateListeners();

	for (auto listener : mListeners)
	{
		if (!listener->frameRenderingQueued(evt))
			return false;
	}

	return true;
}

bool MasterOgreFrameListener::frameEnded(const FrameEvent& evt)
{
	UpdateListeners();

	for (auto listener : mListeners)
	{
		if (!listener->frameEnded(evt))
			return false;
	}

	return true;
}
