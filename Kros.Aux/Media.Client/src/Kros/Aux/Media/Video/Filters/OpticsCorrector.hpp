#ifndef Kros_Aux_Media_Video_Filters_OpticsCorrector_hpp
#define Kros_Aux_Media_Video_Filters_OpticsCorrector_hpp

#include <vector>
#include <opencv2/core/mat.hpp>

#include "Kros/Aux/Media/BufferPool.hpp"
#include "Kros/Aux/Media/SimpleConverter.hpp"
#include "Kros/Aux/Media/Video/Frame.hpp"
#include "Kros/Aux/Media/Video/Optics/FrameOpticalState.hpp"

namespace Kros::Aux::Media::Video::Filters
{
	//! \brief Converts Frames to a FrameOpticalState without distortion.
	class OpticsCorrector final :
		public SimpleConverter<Frame, Frame>
	{
		public:
			OpticsCorrector(const Optics::FrameOpticalState &inputState, bool stereoRectifies = false);
			OpticsCorrector(Optics::FrameOpticalState &&inputState, bool stereoRectifies = false);

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const override final;

			virtual Utils::poly_flyweight<Frame::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<Frame::Format> &inputFormat
			) const override final;

			const Optics::FrameOpticalState &GetInputState() const;
			Optics::FrameOpticalState GetOutputState() const;
		protected:
			virtual void HandleFormatChange(const Control::FormatChange &formatChange) override;
			virtual void Convert(Frame&& in, Frame& out) override final;
		private:
			Optics::FrameOpticalState mInputState;
			bool mStereoRectifies;
			BufferPool mBufferPool;
			std::vector<cv::Mat> mUndistortRectifyMaps;
	};
}

#endif
