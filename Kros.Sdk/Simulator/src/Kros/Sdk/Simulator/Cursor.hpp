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

#ifndef Kros_Sdk_Simulator_Cursor_hpp
#define Kros_Sdk_Simulator_Cursor_hpp

#include <Kros/XrUi/StylableEntity.hpp>
#include <Kros/XrUi/Scenes/Lighting/PointLight.hpp>

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::Sdk::Simulator
{
	//! \brief A 3D cursor Entity used by DesktopViewer.
	class Cursor :
		public XrUi::StylableEntity
	{
		public:
			enum class Mode
			{
				Normal,
				Push
			};

			Cursor();
			~Cursor();

			using Entity::SetPose;
			using Entity::SetPosition;
			using Entity::SetOrientation;
			using Entity::SetAbsoluteOrientation;

			Mode GetMode() const;
			void SetMode(Mode mode);
		protected:
			virtual void HandleEffectiveStyleChanged(const XrUi::Styling::Style &oldStyle, const XrUi::Styling::Style &newStyle) override;
		private:
			Mode mMode;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
			std::unique_ptr<XrUi::Scenes::PointLight> mLight;
	};
}

#endif
