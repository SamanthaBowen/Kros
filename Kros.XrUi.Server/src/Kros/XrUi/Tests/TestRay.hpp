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

#ifndef Kros_XrUi_TestRay_hpp
#define Kros_XrUi_TestRay_hpp

#include "Kros/XrUi/StylableEntity.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::XrUi::Tests
{
	class TestRay :
		public StylableEntity
	{
		public:
			TestRay();
			virtual ~TestRay();

			using Entity::SetPose;
			using Entity::SetPosition;
			using Entity::SetOrientation;

			void SetDirection(boost::qvm::vec<double, 3> direction);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			boost::units::quantity<boost::units::si::length> mSkip;
			boost::units::quantity<boost::units::si::length> mLength;
			std::unique_ptr<detail::Parts::Cube> mCube;

			void UpdateCube();
	};
}

#endif
