#include "Vlc.hpp"

using namespace Kros::Sdk::Simulator::Mockups::MediaControl;

namespace
{
	struct InstanceHolder
	{
		libvlc_instance_t* Instance;

		InstanceHolder();
		~InstanceHolder();
	};

	InstanceHolder::InstanceHolder() :
		Instance(libvlc_new(0, nullptr))
	{
	}

	InstanceHolder::~InstanceHolder()
	{
		libvlc_release(Instance);
	}
}

libvlc_instance_t* detail::GetVlcInstance()
{
	static InstanceHolder gInstanceHolder;

	return gInstanceHolder.Instance;
}
