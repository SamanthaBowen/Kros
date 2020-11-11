#ifndef Unicorn_Aux_Media_Video_StereoChannel_hpp
#define Unicorn_Aux_Media_Video_StereoChannel_hpp

#include <cstdint>
#include <Unicorn/Utils/enum_set.hpp>
#include <Unicorn/Utils/Typetraits/enum_traits.hpp>

namespace Unicorn::Aux::Media::Video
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

namespace Unicorn::Utils
{
	template <>
	class enum_traits<Unicorn::Aux::Media::Video::StereoChannel>
	{
		public:
			static constexpr bool is_specialized = true;
			
			static constexpr Unicorn::Aux::Media::Video::StereoChannel lowest()	{ return Unicorn::Aux::Media::Video::StereoChannel::Center; }
			static constexpr Unicorn::Aux::Media::Video::StereoChannel max()	{ return Unicorn::Aux::Media::Video::StereoChannel::Right; }
	};
}

namespace Unicorn::Aux::Media::Video
{
	namespace StereoChannelSet
	{
		extern Utils::enum_set<StereoChannel> Mono;
		extern Utils::enum_set<StereoChannel> Stereo;
	}
}

#endif
