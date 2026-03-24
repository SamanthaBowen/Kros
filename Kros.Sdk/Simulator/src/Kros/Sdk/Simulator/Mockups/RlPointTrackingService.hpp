/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Sdk_Simulator_Mockups_RlPointTrackingService_hpp
#define Kros_Sdk_Simulator_Mockups_RlPointTrackingService_hpp

#include <memory>
#include <optional>
#include <unordered_map>

#include <opencv2/objdetect.hpp>
#include <Kros/XrUi/Layers/RlLayer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Tests/TestRay.hpp>

#include "RlMarker.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Kros::Sdk::Simulator::Mockups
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
			std::atomic_bool mIsEnabled;
			boost::signals2::signal<void (bool oldIsEnabled, bool newIsEnabled)> mIsEnabledChanged;

			std::shared_ptr<XrUi::Layers::RlLayer> mLayer;
			std::unique_ptr<Aux::Media::InStream> mVideoStream;
			int mTrackingSkipFramesLeft;

			std::unique_ptr<cv::QRCodeDetector> mQrCodeDetector;

			// QR Code detection data
			std::unordered_map<Aux::Media::Video::StereoChannel, std::optional<Utils::Geometry::Ray>> mRlRays;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::optional<Utils::Text::utf8>> mRlTexts;

			// UI objects
			std::shared_ptr<RlPoint> mRlPoint;
			std::unique_ptr<Mockups::RlMarker> mRlMarker;
			XrUi::Widgets::Features::Label *mRlMarkerLabel;
			
			// thread processing
			std::thread mThread;

			void UpdateQrData();
			void ResetQrData();
			void UpdateUi();

			void HandleThread();
	};

	template <typename Handler>
	inline boost::signals2::connection RlPointTrackingService::AddIsEnabledChangedHandler(Handler &&handler)
	{
		return mIsEnabledChanged.connect(std::forward<Handler>(handler));
	}
}

#endif
