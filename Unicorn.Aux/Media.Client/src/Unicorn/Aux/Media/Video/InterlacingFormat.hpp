#ifndef Unicorn_Aux_Media_Video_InterlacingFormat_hpp
#define Unicorn_Aux_Media_Video_InterlacingFormat_hpp

#include "VideoFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class InterlacingFormat :
		public VideoFormat
	{
		public:
			virtual ~InterlacingFormat() = default;

			// TODO: _.Fields : list(struct { Position, BufferFormat })
	};
}

#endif
