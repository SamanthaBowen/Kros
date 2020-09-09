#ifndef Unicorn_Xr_Layers_RlLayer_hpp
#define Unicorn_Xr_Layers_RlLayer_hpp

#include <mutex>

#include <Unicorn/Aux/Media/SourcePin.hpp>
#include <Unicorn/Aux/Media/Video/Filters/OpticsCorrector.hpp>
#include <Unicorn/Aux/Media/Video/Optics/FrameOpticalState.hpp>

#include "Unicorn/Xr/Layer.hpp"

namespace Unicorn::Xr::Layers
{
	class RlLayer :
		public Layer
	{
		public:
			RlLayer
			(
				Geometry::Space space,
				std::shared_ptr<Aux::Media::SourcePin> passthroughVideo, Aux::Media::Video::Optics::FrameOpticalState optics,
				Geometry::Length approximateDepth = Geometry::Length::from_value(std::numeric_limits<double>::infinity())
			);

			~RlLayer();
		protected:
			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			class ViewInfo;

			Geometry::Space mSpace;
			std::shared_ptr<Aux::Media::SourcePin> mPassthroughVideo;
			Aux::Media::Video::Filters::OpticsCorrector mOpticsCorrector;
			std::unique_ptr<Aux::Media::InStream> mVideoInput;
			Geometry::Length mApproximateDepth;

			std::mutex mMutex;
			Utils::poly_any<Aux::Media::Video::Frame> mCurrentFrame;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::unique_ptr<ViewInfo>> mViewInfos;

			void HandleMessage(Utils::poly_any<Aux::Media::Message> message);
			void HandleMessage(Utils::poly_any<Aux::Media::Control::FormatChange> formatChange);
			void HandleMessage(Utils::poly_any<Aux::Media::Video::Frame> frame);
			void HandleMessage(Utils::poly_any<Aux::Media::Control::EndOfStream> eos);
	};
}

#endif
