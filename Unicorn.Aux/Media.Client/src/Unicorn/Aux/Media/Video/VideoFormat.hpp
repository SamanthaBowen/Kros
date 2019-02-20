#ifndef Unicorn_Aux_Media_Video_VideoFormat_hpp
#define Unicorn_Aux_Media_Video_VideoFormat_hpp

#include "Unicorn/Aux/Media/StreamFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class VideoFormat :
		public StreamFormat
	{
		public:
			virtual ~VideoFormat() = default;
	};
}

#endif
