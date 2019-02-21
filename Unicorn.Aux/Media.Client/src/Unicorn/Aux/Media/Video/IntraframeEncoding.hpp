#ifndef Unicorn_Aux_Media_Video_IntraframeEncoding_hpp
#define Unicorn_Aux_Media_Video_IntraframeEncoding_hpp

#include <memory>

#include "VideoEncoding.hpp"
#include "BufferEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	class IntraframeEncoding :
		public VideoEncoding
	{
		public:
			IntraframeEncoding(BufferEncoding frameFormat);
			virtual ~IntraframeEncoding() = default;

			virtual bool equals(const StreamEncoding &other) const override;
			virtual size_t hash_code() const override;
			virtual StreamEncoding *clone() const& override;

			BufferEncoding GetFrameEncoding() const;
		private:
			BufferEncoding mFrameEncoding;
	};

	inline IntraframeEncoding::IntraframeEncoding(BufferEncoding frameEncoding) :
		mFrameEncoding(frameEncoding)
	{
	}

	inline bool IntraframeEncoding::equals(const StreamEncoding &other) const
	{
		if (const auto otherF = dynamic_cast<const IntraframeEncoding *>(&other))
			return mFrameEncoding == otherF->mFrameEncoding;
		else
			return false;
	}

	inline size_t IntraframeEncoding::hash_code() const
	{
		return
			Utils::combined_hash
			(
				std::type_index(typeid(IntraframeEncoding)),
				mFrameEncoding
			);
	}

	inline StreamEncoding *IntraframeEncoding::clone() const&
	{
		return new IntraframeEncoding(*this);
	}

	inline BufferEncoding IntraframeEncoding::GetFrameEncoding() const
	{
		return mFrameEncoding;
	}
}

#endif
