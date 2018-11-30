#ifndef Unicorn_Sdk_Simulator_Viewers_ArCameraSet_hpp
#define Unicorn_Sdk_Simulator_Viewers_ArCameraSet_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

#include "ArCamera.hpp"
#include "StereoChannel.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class ArCameraSet :
		public Xr::MovableEntity
	{
		public:
			ArCameraSet(std::unique_ptr<ArCamera> mono, std::unique_ptr<ArCamera> left, std::unique_ptr<ArCamera> right);

			void SetFindsChessboard(bool findsChessboard);

			void Update();
			void PrepareForRendering(StereoChannel channel);
		private:
			std::unique_ptr<ArCamera> mMono;
			std::unique_ptr<ArCamera> mLeft;
			std::unique_ptr<ArCamera> mRight;

			void FindChessboard(ArCamera &camera, cv::UMat &in, cv::UMat &out);
	};
}

#endif
