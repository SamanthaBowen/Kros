#ifndef Unicorn_Aux_Media_Video_Frame_hpp
#define Unicorn_Aux_Media_Video_Frame_hpp

#include <memory>
#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

#include "Unicorn/Aux/Media/Message.hpp"
#include "Image.hpp"
#include "FrameFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class Frame :
		public Media::Message
	{
		public:
			using Format = FrameFormat;
			static constexpr const Element Element = Element::Video;

			Frame(const Frame &other) = default;
			Frame(Frame &&other) = default;
			Frame(const Utils::poly_flyweight<Format> &format);

			Frame &operator =(const Frame &frame) = default;
			Frame &operator =(Frame &&frame) = default;

			virtual Message *clone() const& override;
			virtual Message *clone() && override;

			const Utils::poly_flyweight<Format> &GetFormat() const;
			// TODO: Map from Stereoscopic (and Free Viewpoint?) Channel to Buffer (e.g. Mono Buffer, Stereo Left Buffer)
			Image &GetImage();
			const Image &GetImage() const;
		private:
			Utils::poly_flyweight<Format> mFormat;
			Image mImage;

			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const override final;
	};

	inline Message *Frame::clone() const&
	{
		return new Frame(*this);
	}

	inline Message *Frame::clone() &&
	{
		return new Frame(std::move(*this));
	}

	inline const Utils::poly_flyweight<Frame::Format> &Frame::GetFormat() const
	{
		return mFormat;
	}

	inline Utils::poly_flyweight<MessageFormat> Frame::GetFormatImpl() const
	{
		return GetFormat();
	}

	inline Image &Frame::GetImage()
	{
		return mImage;
	}

	inline const Image &Frame::GetImage() const
	{
		return mImage;
	}
}

#endif
