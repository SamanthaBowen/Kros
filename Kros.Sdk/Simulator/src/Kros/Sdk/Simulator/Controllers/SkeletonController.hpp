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

#ifndef Kros_Sdk_Simulator_Controllers_SkeletonController_hpp
#define Kros_Sdk_Simulator_Controllers_SkeletonController_hpp

#include <Kros/Aux/Input/Controller.hpp>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

namespace Kros::Sdk::Simulator::Controllers
{
	class SkeletonController :
		public Aux::Input::Controller
	{
		public:
			SkeletonController();
			virtual ~SkeletonController() = default;

			void SetOrigin(XrUi::Geometry::Space space);
			virtual void Update() = 0;

			const XrUi::Input::Skeletons::Skeleton &GetSkeleton() const;
		protected:
			XrUi::Input::Skeletons::Skeleton &GetSkeletonImpl();
		private:
			std::unique_ptr<XrUi::Input::Skeletons::Skeleton> mSkeleton;

			SkeletonController(std::unique_ptr<XrUi::Input::Skeletons::Skeleton> skeleton);
	};
}

#endif
