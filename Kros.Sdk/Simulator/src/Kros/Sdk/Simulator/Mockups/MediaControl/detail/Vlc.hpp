#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_detail_Vlc_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_detail_Vlc_hpp

#include <vlc/vlc.h>

namespace Kros::Sdk::Simulator::Mockups::MediaControl::detail
{
	libvlc_instance_t* GetVlcInstance();
}

#endif
