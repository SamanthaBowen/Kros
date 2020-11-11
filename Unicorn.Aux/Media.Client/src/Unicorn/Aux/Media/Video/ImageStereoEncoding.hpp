#ifndef Unicorn_Aux_Media_Video_ImageStereoEncoding_hpp
#define Unicorn_Aux_Media_Video_ImageStereoEncoding_hpp

namespace Unicorn::Aux::Media::Video
{
	//! \brief An encoding scheme for storing stereo channels as an image or images.
	enum class ImageStereoEncoding
	{
		WholeCenter,
		WholeLeft,
		WholeRight,
		SideBySideLeftRight,
	};
}

#endif
