#ifndef Kros_Aux_Media_Video_VideoEncoding_hpp
#define Kros_Aux_Media_Video_VideoEncoding_hpp

#include "Kros/Aux/Media/StreamEncoding.hpp"

namespace Kros::Aux::Media::Video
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
