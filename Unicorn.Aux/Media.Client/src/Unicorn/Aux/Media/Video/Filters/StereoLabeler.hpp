#ifndef Unicorn_Aux_Media_Video_Filters_StereoLabeler_hpp
#define Unicorn_Aux_Media_Video_Filters_StereoLabeler_hpp

#include <atomic>
#include <thread>

#include "Unicorn/Aux/Media/BufferPool.hpp"
#include "Unicorn/Aux/Media/SimpleCodec.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"
#include "Unicorn/Aux/Media/Video/StereoEncoding.hpp"

namespace Unicorn::Aux::Media::Video::Filters
{
	class StereoLabeler final :
		public SimpleCodec<Frame, Frame>	// TODO: This is not a codec, but it's easy to use. Maybe rename SimpleCodec to SimpleConverter?
	{
		public:
			StereoLabeler(StereoEncoding encoding);
			virtual ~StereoLabeler() = default;

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const override final;

			virtual Utils::poly_flyweight<Frame::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<Frame::Format> &inputFormat
			) const override final;
		protected:
			virtual void ConvertImpl(Frame &&in, Frame &out) override final;
		private:
			StereoEncoding mEncoding;
	};
}

#endif
