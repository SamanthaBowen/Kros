#ifndef Unicorn_Aux_Media_Video_FrameFormat_hpp
#define Unicorn_Aux_Media_Video_FrameFormat_hpp

#include <typeindex>
#include <typeinfo>
#include <boost/flyweight.hpp>
#include <Unicorn/Utils/Hash/hash.hpp>

#include "Unicorn/Aux/Media/MessageFormat.hpp"
#include "BufferFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class Frame;

	class FrameFormat :
		public detail::MessageFormat_<Frame>
	{
		public:
			static FrameFormat GetRgbFormat
			(
				RgbBufferEncoding encoding,
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			static FrameFormat GetMjpegFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			FrameFormat(const BufferFormat &bufferFormat);

			virtual bool equals(const MessageFormat &other) const override;
			virtual size_t hash_code() const override;
			virtual MessageFormat *clone() const& override;

			const BufferFormat &GetBufferFormat() const;
		private:
			boost::flyweight<BufferFormat> mBufferFormat;
	};
}

#include "Frame.hpp"

namespace Unicorn::Aux::Media::Video
{
	inline FrameFormat::FrameFormat(const BufferFormat &bufferFormat) :
		mBufferFormat(bufferFormat)
	{
	}

	inline bool FrameFormat::equals(const MessageFormat &other) const
	{
		if (const auto otherF = dynamic_cast<const FrameFormat *>(&other))
			return mBufferFormat == otherF->mBufferFormat;
		else
			return false;
	}

	inline size_t FrameFormat::hash_code() const
	{
		return
			Utils::combined_hash
			(
				std::type_index(typeid(FrameFormat)),
				mBufferFormat
			);
	}

	inline MessageFormat *FrameFormat::clone() const&
	{
		return new FrameFormat(*this);
	}

	inline const BufferFormat &FrameFormat::GetBufferFormat() const
	{
		return mBufferFormat;
	}

	inline size_t hash_value(const FrameFormat &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::Video::FrameFormat>
	{
		size_t operator()(const Unicorn::Aux::Media::Video::FrameFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
