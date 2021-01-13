#ifndef Unicorn_Sdk_Simulator_Mockups_RlPointTrackingService_hpp
#define Unicorn_Sdk_Simulator_Mockups_RlPointTrackingService_hpp

#include <memory>
#include <optional>
#include <unordered_map>

#include <opencv2/objdetect.hpp>
#include <Unicorn/Xr/Layers/RlLayer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Tests/TestRay.hpp>

#include "RlMarker.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief Service for tracking a single QR Code.
	class RlPointTrackingService
	{
		friend Viewers::SimulatorViewer;

		public:
			RlPointTrackingService(Viewers::SimulatorViewer *viewer);
			~RlPointTrackingService();

			bool GetIsEnabled();
			void SetIsEnabled(bool isEnabled);

			template <typename Handler>
			boost::signals2::connection AddIsEnabledChangedHandler(Handler &&handler);
		private:
			Viewers::SimulatorViewer *mViewer;
			bool mIsEnabled;
			boost::signals2::signal<void (bool oldIsEnabled, bool newIsEnabled)> mIsEnabledChanged;

			std::shared_ptr<Xr::Layers::RlLayer> mLayer;
			std::unique_ptr<Aux::Media::InStream> mVideoStream;
			int mTrackingSkipFramesLeft;
			cv::QRCodeDetector mQrCodeDetector;
			std::shared_ptr<RlPoint> mRlPoint;
			std::unique_ptr<Mockups::RlMarker> mRlMarker;
			Xr::Widgets::Features::Label *mRlMarkerLabel;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::optional<Utils::Geometry::Ray>> mRlRays;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::optional<Utils::Text::utf8>> mRlTexts;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::unique_ptr<Xr::Tests::TestRay>> mRlTestRays;

			void HandleTick();
			void Reset();
	};

	template <typename Handler>
	inline boost::signals2::connection RlPointTrackingService::AddIsEnabledChangedHandler(Handler &&handler)
	{
		return mIsEnabledChanged.connect(std::forward<Handler>(handler));
	}
}

#endif
