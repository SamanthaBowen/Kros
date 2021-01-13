#ifndef Kros_Aux_Media_Element_hpp
#define Kros_Aux_Media_Element_hpp

namespace Kros::Aux::Media
{
	//! \brief Identifies a type of content present in a media stream (e.g. Video, Audio, or Captioning).
	enum class Element
	{
		Control,
		Video,
		// TODO: Audio,
		// TODO: Captioning or Captions,
		// TODO: Metadata
	};
}

#endif
