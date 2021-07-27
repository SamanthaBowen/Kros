#ifndef Kros_Aux_Media_Video_Codecs_KrosCodec_hpp
#define Kros_Aux_Media_Video_Codecs_KrosCodec_hpp

#include <atomic>
#include <thread>

#include "Kros/Aux/Media/BufferPool.hpp"
#include "Kros/Aux/Media/SimpleConverter.hpp"
#include "Kros/Aux/Media/Video/Frame.hpp"
#include "Kros/Aux/Media/Video/MacropixelImageEncoding.hpp"

namespace Kros::Aux::Media::Video::Codecs
{
	//! SimpleConverter to B8G8R8.
	class KrosCodec final :
		public SimpleConverter<Frame, Frame>
	{
		public:
			virtual ~KrosCodec() = default;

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
