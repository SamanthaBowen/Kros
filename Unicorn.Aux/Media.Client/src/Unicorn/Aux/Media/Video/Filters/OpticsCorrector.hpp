#ifndef Unicorn_Aux_Media_Video_Filters_OpticsCorrector_hpp
#define Unicorn_Aux_Media_Video_Filters_OpticsCorrector_hpp

#include <vector>
#include <opencv2/core/mat.hpp>

#include "Unicorn/Aux/Media/BufferPool.hpp"
#include "Unicorn/Aux/Media/SimpleConverter.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"
#include "Unicorn/Aux/Media/Video/Optics/FrameOpticsState.hpp"

namespace Unicorn::Aux::Media::Video::Filters
{
	class OpticsCorrector final :
		public SimpleConverter<Frame, Frame>
	{
		public:
			OpticsCorrector(const Optics::FrameOpticsState &inputState);
			OpticsCorrector(Optics::FrameOpticsState &&inputState);

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const override final;

			virtual Utils::poly_flyweight<Frame::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<Frame::Format> &inputFormat
			) const override final;
		protected:
			virtual void HandleFormatChange(const Control::FormatChange &formatChange) override;
			virtual void ConvertImpl(Frame &&in, Frame &out) override final;
		private:
			Optics::FrameOpticsState mInputState;
			BufferPool mBufferPool;
			std::vector<cv::Mat> mUndistortRectifyMaps;
	};
}

#endif
