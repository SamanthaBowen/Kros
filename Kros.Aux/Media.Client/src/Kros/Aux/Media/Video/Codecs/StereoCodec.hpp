#ifndef Kros_Aux_Media_Video_Codecs_StereoCodec_hpp
#define Kros_Aux_Media_Video_Codecs_StereoCodec_hpp

#include <atomic>
#include <thread>

#include "Kros/Aux/Media/BufferPool.hpp"
#include "Kros/Aux/Media/SimpleConverter.hpp"
#include "Kros/Aux/Media/Video/Frame.hpp"
#include "Kros/Aux/Media/Video/StereoEncoding.hpp"

namespace Kros::Aux::Media::Video::Codecs
{
	//! Converts Frames between StereoEncodings.
	class StereoCodec final :
		public SimpleConverter<Frame, Frame>
	{
		public:
			//\param encoding The destination encoding.
			StereoCodec(StereoEncoding encoding);
			virtual ~StereoCodec() = default;

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const override final;

			virtual Utils::poly_flyweight<Frame::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<Frame::Format> &inputFormat
			) const override final;
		protected:
			virtual void Convert(Frame &&in, Frame &out) override final;
		private:
			StereoEncoding mEncoding;
			BufferPool mBufferPool;
	};
}

#endif
