#ifndef Unicorn_Aux_Media_Video_IntraframeFormat_hpp
#define Unicorn_Aux_Media_Video_IntraframeFormat_hpp

#include <memory>

#include "FrameFormat.hpp"
#include "VideoFormat.hpp"
#include "IntraframeEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	class IntraframeFormat :
		public VideoFormat
	{
		public:
			IntraframeFormat(const Utils::poly_flyweight<FrameFormat> &frameFormat);
			virtual ~IntraframeFormat() = default;

			virtual bool equals(const StreamFormat &other) const override;
			virtual size_t hash_code() const override;
			virtual StreamFormat *clone() const& override;

			const FrameFormat &GetFrameFormat() const;
		private:
			Utils::poly_flyweight<FrameFormat> mFrameFormat;

			virtual Utils::poly_flyweight<VideoEncoding> GetEncodingVideoImpl() const override;
	};

	inline bool IntraframeFormat::equals(const StreamFormat &other) const
	{
		if (const auto otherF = dynamic_cast<const IntraframeFormat *>(&other))
			return mFrameFormat == otherF->mFrameFormat;
		else
			return false;
	}

	inline size_t IntraframeFormat::hash_code() const
	{
		return
			Utils::combined_hash
			(
				std::type_index(typeid(IntraframeFormat)),
				mFrameFormat
			);
	}

	inline StreamFormat *IntraframeFormat::clone() const&
	{
		return new IntraframeFormat(*this);
	}

	inline Utils::poly_flyweight<VideoEncoding> IntraframeFormat::GetEncodingVideoImpl() const
	{
		return IntraframeEncoding(mFrameFormat.get().GetBufferFormat().GetEncoding());
	}

	inline const FrameFormat &IntraframeFormat::GetFrameFormat() const
	{
		return mFrameFormat;
	}
}

#endif
