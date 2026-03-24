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

#ifndef Kros_XrUi_Layers_RlLayer_hpp
#define Kros_XrUi_Layers_RlLayer_hpp

#include <mutex>

#include <Kros/Aux/Media/SourcePin.hpp>
#include <Kros/Aux/Media/Filters/DynamicFilter.hpp>
#include <Kros/Aux/Media/Filters/Gauge.hpp>
#include <Kros/Aux/Media/Nodes/DynamicTee.hpp>
#include <Kros/Aux/Media/Video/Filters/OpticsCorrector.hpp>
#include <Kros/Aux/Media/Video/Optics/FrameOpticalState.hpp>

#include "Kros/XrUi/Layer.hpp"
#include "Kros/XrUi/Scenes/HandlePool.hpp"

namespace Kros::XrUi::Layers
{
	//! \brief A real life (RL) Layer implemented using input video streams from real life cameras.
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

			//! \brief Get the reference space of the real life cameras.
			Geometry::Space GetSpace() const;

			//! \brief Get the extrinsic and intrinsic properties of the cameras, without optical distortions.
			const Aux::Media::Video::Optics::FrameOpticalState& GetCorrectedOptics() const;

			std::shared_ptr<Aux::Media::SourcePin> CreateVideoPin();

			//! \brief Open a copy of the camera set's video stream.
			std::unique_ptr<Aux::Media::InStream> OpenVideo();

			void SetVideoPostFilter(std::unique_ptr<Aux::Media::Filter> filter);

			//! \brief Get the approximate depth from the cameras' images' space to the object that each pixel projects.
			Geometry::Length GetApproximateDepth() const;

			boost::units::quantity<boost::units::si::frequency> GetVideoFramerate() const;
			boost::units::quantity<boost::units::si::frequency> GetRenderFramerate() const;
			boost::units::quantity<boost::units::si::time> GetVideoLatency() const;
		protected:
			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			class ViewInfo;

			Geometry::Space mSpace;
			std::shared_ptr<Aux::Media::SourcePin> mPassthroughVideo;
			Aux::Media::Video::Optics::FrameOpticalState mOpticsUncorrected;
			Aux::Media::Video::Filters::OpticsCorrector mOpticsCorrector;
			Aux::Media::Video::Optics::FrameOpticalState mOpticsCorrected;
			Aux::Media::Filters::Gauge mGauge;
			Aux::Media::Nodes::DynamicTee mVideoTee;
			Aux::Media::Filters::DynamicFilter mVideoPostFilter;
			std::unique_ptr<Aux::Media::InStream> mVideoInput;
			Geometry::Length mApproximateDepth;

			std::optional<std::chrono::steady_clock::time_point> mRenderTimeLast;
			boost::units::quantity<boost::units::si::time> mRenderInterval;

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
