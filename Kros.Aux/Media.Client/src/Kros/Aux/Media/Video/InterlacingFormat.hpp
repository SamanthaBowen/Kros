#ifndef Kros_Aux_Media_Video_InterlacingFormat_hpp
#define Kros_Aux_Media_Video_InterlacingFormat_hpp

#include "VideoFormat.hpp"

namespace Kros::Aux::Media::Video
{
	class InterlacingFormat :
		public VideoFormat
	{
		public:
			virtual ~InterlacingFormat() = default;

			// TODO: _.Fields : list(struct { Position, ImageFormat })
	};
}

#endif
