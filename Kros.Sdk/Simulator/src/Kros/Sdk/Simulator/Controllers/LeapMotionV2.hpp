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

#ifndef Kros_Sdk_Simulator_Controllers_LeapMotionV2_hpp
#define Kros_Sdk_Simulator_Controllers_LeapMotionV2_hpp

#ifdef WITH_LEAPV2

#include <atomic>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

namespace Kros::Sdk::Simulator::Controllers
{
	//! \brief Provides a partial Skeleton using the Leap Motion V2 API.
	class LeapMotionV2 :
		public SkeletonController
	{
		public:
			LeapMotionV2();
			~LeapMotionV2();

			void Update();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
			std::atomic_bool mConnected;

			void HandleConnected();
			void HandleDisconnected();
	};
}

#endif // #ifdef WITH_LEAPV2

#endif
