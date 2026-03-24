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

#ifndef Kros_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp
#define Kros_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp

#include <atomic>
#include <string_view>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

#include "SkeletonController.hpp"
#include "RemoteSkeletonAuthority.hpp"

namespace Kros::Sdk::Simulator::Controllers
{
	//! \brief Provides a Skeleton using a remote skeleton server.
	class RemoteSkeletonController :
		public SkeletonController
	{
		public:
			RemoteSkeletonController(const RemoteSkeletonAuthority& authority, bool useTls);
			~RemoteSkeletonController();

			void Update();
		private:
			class Impl;

			std::unique_ptr<Impl> mImpl;
	};
}

#endif
