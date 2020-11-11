#ifndef Unicorn_Aux_Media_Video_Codecs_UnicornCodec_hpp
#define Unicorn_Aux_Media_Video_Codecs_UnicornCodec_hpp

#include <atomic>
#include <thread>

#include "Unicorn/Aux/Media/BufferPool.hpp"
#include "Unicorn/Aux/Media/SimpleConverter.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"

namespace Unicorn::Aux::Media::Video::Codecs
{
	//! SimpleConverter to B8G8R8.
	class UnicornCodec final :
		public SimpleConverter<Frame, Frame>
	{
		public:
			virtual ~UnicornCodec() = default;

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

			void ConvertYuv422(Image &&in, Image &out, MacropixelImageEncoding inEncoding);
	};
}

#endif
