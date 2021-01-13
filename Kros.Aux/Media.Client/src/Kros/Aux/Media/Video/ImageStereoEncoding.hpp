#ifndef Kros_Aux_Media_Video_ImageStereoEncoding_hpp
#define Kros_Aux_Media_Video_ImageStereoEncoding_hpp

namespace Kros::Aux::Media::Video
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
