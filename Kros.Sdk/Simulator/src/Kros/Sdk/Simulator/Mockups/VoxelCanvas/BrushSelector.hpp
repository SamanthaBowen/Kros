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

#ifndef Kros_Sdk_Simulator_Mockups_VoxelCanvas_BrushSelector_hpp
#define Kros_Sdk_Simulator_Mockups_VoxelCanvas_BrushSelector_hpp

#include <Kros/XrUi/Sources/Source.hpp>
#include <Kros/XrUi/Widgets/Section.hpp>
#include <Kros/XrUi/Widgets/WrapperWidget.hpp>
#include <Kros/XrUi/Widgets/Containers/FlowContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/Grid2dContainer.hpp>

namespace Kros::Sdk::Simulator::Mockups::VoxelCanvas
{
	//! \brief Pallete from which user can select the active brush material.
	class BrushSelector :
		public XrUi::Widgets::WrapperWidget<XrUi::Widgets::Containers::LinearContainer>
	{
		public:
			BrushSelector(const std::vector<Utils::poly_any<XrUi::Scenes::Material>> &materials);

			std::shared_ptr<XrUi::Sources::Source<size_t>> GetMaterialIndexSource();
		private:
			std::unique_ptr<XrUi::Widgets::Section> mMaterialDisplay;

			// TODO: Switch back to FlowContainer once size option issues are worked out.
			std::unique_ptr<XrUi::Widgets::Containers::Grid2dContainer> mMaterialsContainer;

			std::vector<Utils::poly_any<XrUi::Scenes::Material>> mMaterials;
			std::shared_ptr<XrUi::Sources::Source<size_t>> mMaterialIndexSource;

			void AddMaterialButton(size_t materialIndex);

			void SetMaterial(size_t materialIndex);
	};

	inline std::shared_ptr<XrUi::Sources::Source<size_t>> BrushSelector::GetMaterialIndexSource()
	{
		return mMaterialIndexSource;
	}
}

#endif
