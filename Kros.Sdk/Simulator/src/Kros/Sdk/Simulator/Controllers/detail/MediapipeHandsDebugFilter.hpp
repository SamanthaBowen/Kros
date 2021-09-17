#ifndef Kros_Sdk_Simulator_Controllers_detail_MediapipeHandsDebugFilter_hpp
#define Kros_Sdk_Simulator_Controllers_detail_MediapipeHandsDebugFilter_hpp

#ifdef KROS_WITH_MEDIAPIPE

#include <mutex>

#include <Kros/Utils/enum_map.hpp>
#include <Kros/Aux/Media/SimpleConverter.hpp>
#include <Kros/Aux/Media/Video/Frame.hpp>
#include <mediapipe-solutions/hands/hands.h>

namespace Kros::Sdk::Simulator::Controllers::detail
{
	class MediapipeHandsDebugFilter final :
		public Aux::Media::SimpleConverter<Aux::Media::Video::Frame, Aux::Media::Video::Frame>
	{
		public:
			virtual Utils::poly_flyweight<Aux::Media::StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<Aux::Media::StreamFormat> &inputFormat
			) const override final;

			virtual Utils::poly_flyweight<Aux::Media::Video::Frame::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<Aux::Media::Video::Frame::Format> &inputFormat
			) const override final;

			void UpdateLandmarks
			(
				Utils::enum_map
				<
					Aux::Media::Video::StereoChannel,
					std::unordered_map<mediapipe_solutions::Handedness, mediapipe_solutions::HandNormalizedLandmarkList>
				>
				landmarks
			);
		protected:
			virtual void Convert(Aux::Media::Video::Frame &&in, Aux::Media::Video::Frame &out) override final;
		private:
			Utils::enum_map
			<
				Aux::Media::Video::StereoChannel,
				std::unordered_map<mediapipe_solutions::Handedness, mediapipe_solutions::HandNormalizedLandmarkList>
			>
			mLandmarks;
			std::mutex mMutex;
	};
}

#endif

#endif
