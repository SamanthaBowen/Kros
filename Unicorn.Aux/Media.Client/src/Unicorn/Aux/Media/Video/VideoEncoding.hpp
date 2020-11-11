#ifndef Unicorn_Aux_Media_Video_VideoEncoding_hpp
#define Unicorn_Aux_Media_Video_VideoEncoding_hpp

#include "Unicorn/Aux/Media/StreamEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	//! \brief Base class of StreamEncodings for video.
	class VideoEncoding :
		public StreamEncoding
	{
		public:
			virtual ~VideoEncoding() = default;
	};
}

#endif
