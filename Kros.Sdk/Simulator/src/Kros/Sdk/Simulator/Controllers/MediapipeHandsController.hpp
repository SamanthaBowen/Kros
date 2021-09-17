#ifndef Kros_Sdk_Simulator_Controllers_MediapipeHandsController_hpp
#define Kros_Sdk_Simulator_Controllers_MediapipeHandsController_hpp

#ifdef KROS_WITH_MEDIAPIPE

#include <atomic>
#include <string_view>
#include <Kros/XrUi/Layers/RlLayer.hpp>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

#include "SkeletonController.hpp"

namespace Kros::Sdk::Simulator::Controllers
{
	//! \brief Provides a Skeleton using MediaPipe.
	class MediapipeHandsController :
		public SkeletonController
	{
		public:
			MediapipeHandsController(std::shared_ptr<XrUi::Layers::RlLayer> rlLayer);
			~MediapipeHandsController();

			void Update();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
	};
}

#endif

#endif
