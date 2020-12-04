#ifndef Unicorn_Sdk_Simulator_Viewers_ArCameraSet_hpp
#define Unicorn_Sdk_Simulator_Viewers_ArCameraSet_hpp

#include <atomic>
#include <mutex>
#include <thread>
#include <unordered_map>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>

#include <Unicorn/Aux/Media/Video/StereoChannel.hpp>

#include <Unicorn/Xr/MovableEntity.hpp>

#include "ArCamera.hpp"
#include "Unicorn/Sdk/Simulator/detail/CameraSetInfo.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	//! \cond DEPRECATED
	class [[deprecated]] ArCameraSet :
		public Xr::MovableEntity
	{
		friend class Viewers::ArCamera;

		public:
			using Duration = boost::units::quantity<boost::units::si::time>;
			using Frequency = boost::units::quantity<boost::units::si::frequency>;

			ArCameraSet(std::unique_ptr<Simulator::detail::CameraSetInfo> &&info);
			~ArCameraSet();

			ArCamera *GetMonoCamera() const;
			ArCamera *GetLeftCamera() const;
			ArCamera *GetRightCamera() const;

			Frequency GetPossibleFramerate() const;
			Frequency GetActualFramerate() const;
			Duration GetLatency() const;

			void SetCalibrationHandler(std::function<bool(ArCamera &camera, cv::UMat &in, cv::UMat &out)> &&handler);

			void Update();
			void PrepareForRendering(std::optional<Aux::Media::Video::StereoChannel> channel);
		private:
			std::unique_ptr<Simulator::detail::CameraSetInfo> mInfo;

			std::unique_ptr<ArCamera> mMono;
			std::unique_ptr<ArCamera> mLeft;
			std::unique_ptr<ArCamera> mRight;

			std::atomic_bool mFrameReady;
			
			std::atomic<double> mFramerateActualInHz;

			std::atomic_bool mIsDestructing;
			//std::mutex mRetrievedFrameMutex;
			std::thread mFrameRetrievalThread;

			std::function<bool(ArCamera &camera, cv::UMat &in, cv::UMat &out)> mCalibrationHandler;

			void UpdateStereoRectify();
			std::unique_ptr<ArCamera> CreateCameraUnowned(const std::optional<Simulator::detail::CameraPlacement> &cameraPlacement);
			void OpenCameraStream(const std::unique_ptr<ArCamera> &camera);
			void GrabAndRetrieveFrame();
			void HandleFrameRetrievalThread();
			bool HandleCalibration(ArCamera &camera, cv::UMat &in, cv::UMat &out);
	};

	inline ArCamera *ArCameraSet::GetMonoCamera() const
	{
		return mMono.get();
	}

	inline ArCamera *ArCameraSet::GetLeftCamera() const
	{
		return mLeft.get();
	}

	inline ArCamera *ArCameraSet::GetRightCamera() const
	{
		return mRight.get();
	}
}

#endif
