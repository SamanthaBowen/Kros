#ifndef Unicorn_Aux_Media_Video_Frame_hpp
#define Unicorn_Aux_Media_Video_Frame_hpp

#include <memory>
#include <Unicorn/Utils/poly_flyweight.hpp>

#include "Unicorn/Aux/Media/Message.hpp"
#include "Buffer.hpp"
#include "FrameFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class Frame :
		public Media::Message
	{
		public:
			using Format = FrameFormat;

			Frame(Frame &&other);
			Frame(const Utils::poly_flyweight<Format> &format);

			const Utils::poly_flyweight<Format> &GetFormat() const;
			Buffer &GetBuffer();
			const Buffer &GetBuffer() const;
		private:
			Utils::poly_flyweight<Format> mFormat;
			Buffer mBuffer;
	};

	inline const Utils::poly_flyweight<Frame::Format> &Frame::GetFormat() const
	{
		return mFormat;
	}

	inline Buffer &Frame::GetBuffer()
	{
		return mBuffer;
	}

	inline const Buffer &Frame::GetBuffer() const
	{
		return mBuffer;
	}
}

#endif
