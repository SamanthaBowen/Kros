#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_detail_TrackImpl_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_detail_TrackImpl_hpp

#include <vlc/vlc.h>

namespace Kros::Sdk::Simulator::Mockups::MediaControl::detail
{
	class TrackImpl
	{
		public:
			libvlc_media_t* Vlc;

			TrackImpl(std::filesystem::path filePath);
			~TrackImpl();
	};
}

#endif
