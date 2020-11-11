#ifndef Unicorn_Aux_Media_Video_Codecs_OpencvCodec_hpp
#define Unicorn_Aux_Media_Video_Codecs_OpencvCodec_hpp

#include <atomic>
#include <thread>

#include "Unicorn/Aux/Media/BufferPool.hpp"
#include "Unicorn/Aux/Media/SimpleConverter.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"

namespace Unicorn::Aux::Media::Video::Codecs
{
	//! SimpleConverter to B8G8R8 using OpenCV.
	class OpencvCodec final :
		public SimpleConverter<Frame, Frame>
	{
		public:
			// TODO: Constructor that accepts destination ImageEncoding (defaults to BGR though)?

			virtual ~OpencvCodec() = default;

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
			BufferPool mBufferPool;

			void Convert(Image &&in, Image &out, int ocvConversionCode);
			void ConvertMjpeg(Image &&in, Image &out);
	};
}

#endif
