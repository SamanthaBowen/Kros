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
