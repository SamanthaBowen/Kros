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

#ifndef Kros_Sdk_Simulator_Playgrounds_PoseSign_hpp
#define Kros_Sdk_Simulator_Playgrounds_PoseSign_hpp

#include <Kros/XrUi/Widgets/Features/Label.hpp>

namespace Kros::XrUi::Tests
{
	class PoseSign :
		public XrUi::Widgets::Features::Label
	{
		public:
			PoseSign(XrUi::Geometry::Space space);
			PoseSign(XrUi::Geometry::Space space, const std::shared_ptr<XrUi::Entity> &trackedEntity);

			~PoseSign();
		private:
			std::shared_ptr<XrUi::Entity> mTrackedEntity;
	};
}

#endif
