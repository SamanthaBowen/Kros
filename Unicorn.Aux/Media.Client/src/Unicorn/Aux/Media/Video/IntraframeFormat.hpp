#ifndef Unicorn_Aux_Media_Video_IntraframeFormat_hpp
#define Unicorn_Aux_Media_Video_IntraframeFormat_hpp

#include <memory>

#include "FrameFormat.hpp"
#include "VideoFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class IntraframeFormat :
		public VideoFormat
	{
		public:
			IntraframeFormat(const FrameFormat &frameFormat);
			virtual ~IntraframeFormat() = default;

			const FrameFormat &GetFrameFormat() const;
		private:
			FrameFormat mFrameFormat;
	};

	IntraframeFormat::IntraframeFormat(const FrameFormat &frameFormat) :
		mFrameFormat(frameFormat)
	{
	}

	const FrameFormat &IntraframeFormat::GetFrameFormat() const
	{
		return mFrameFormat;
	}
}

#endif
