#ifndef Unicorn_Aux_Media_Video_Frame_hpp
#define Unicorn_Aux_Media_Video_Frame_hpp

#include <memory>
#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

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
			static constexpr const Element Element = Element::Video;

			Frame(const Frame &other);
			Frame(Frame &&other);
			Frame(const Utils::poly_flyweight<Format> &format);

			Frame &operator =(const Frame &frame);
			Frame &operator =(Frame &&frame);

			const Utils::poly_flyweight<Format> &GetFormat() const;
			// TODO: Map from Stereoscopic (and Free Viewpoint?) Channel to Buffer (e.g. Mono Buffer, Stereo Left Buffer)
			Buffer &GetBuffer();
			const Buffer &GetBuffer() const;
		private:
			Utils::poly_flyweight<Format> mFormat;
			Buffer mBuffer;

			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const override final;
			virtual void AssignUnchecked(const Message &rhs) override;
			virtual void AssignUnchecked(Message &&rhs) override;
	};

	inline void Frame::AssignUnchecked(const Message &rhs)
	{
		*this = static_cast<const Frame &>(rhs);
	}

	inline void Frame::AssignUnchecked(Message &&rhs)
	{
		*this = std::move(static_cast<Frame &>(rhs));
	}

	inline const Utils::poly_flyweight<Frame::Format> &Frame::GetFormat() const
	{
		return mFormat;
	}

	inline Utils::poly_flyweight<MessageFormat> Frame::GetFormatImpl() const
	{
		return GetFormat();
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
