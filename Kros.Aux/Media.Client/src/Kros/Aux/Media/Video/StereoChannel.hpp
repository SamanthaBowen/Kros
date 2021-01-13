#ifndef Kros_Aux_Media_Video_StereoChannel_hpp
#define Kros_Aux_Media_Video_StereoChannel_hpp

#include <cstdint>
#include <Kros/Utils/enum_set.hpp>
#include <Kros/Utils/Typetraits/enum_traits.hpp>

namespace Kros::Aux::Media::Video
{
	//! \brief Identifies a stereo video view.
	enum class StereoChannel :
		uint8_t
	{
		Center	= 0,
		Left	= 1,
		Right	= 2,
		// TODO: Free Viewpoints?
	};
}

namespace Kros::Utils
{
	template <>
	class enum_traits<Kros::Aux::Media::Video::StereoChannel>
	{
		public:
			static constexpr bool is_specialized = true;
			
			static constexpr Kros::Aux::Media::Video::StereoChannel lowest()	{ return Kros::Aux::Media::Video::StereoChannel::Center; }
			static constexpr Kros::Aux::Media::Video::StereoChannel max()	{ return Kros::Aux::Media::Video::StereoChannel::Right; }
	};
}

namespace Kros::Aux::Media::Video
{
	namespace StereoChannelSet
	{
		extern Utils::enum_set<StereoChannel> Mono;
		extern Utils::enum_set<StereoChannel> Stereo;
	}
}

#endif
