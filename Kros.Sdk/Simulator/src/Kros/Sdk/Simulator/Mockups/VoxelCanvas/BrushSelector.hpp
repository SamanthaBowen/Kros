#ifndef Kros_Sdk_Simulator_Mockups_VoxelCanvas_BrushSelector_hpp
#define Kros_Sdk_Simulator_Mockups_VoxelCanvas_BrushSelector_hpp

#include <Kros/XrUi/Sources/Source.hpp>
#include <Kros/XrUi/Widgets/Section.hpp>
#include <Kros/XrUi/Widgets/WrapperWidget.hpp>
#include <Kros/XrUi/Widgets/Containers/FlowContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>

namespace Kros::Sdk::Simulator::Mockups::VoxelCanvas
{
	//! \brief Pallete from which user can select the active brush material.
	class BrushSelector :
		public XrUi::Widgets::WrapperWidget<XrUi::Widgets::Containers::LinearContainer>
	{
		public:
			BrushSelector(const std::vector<Utils::poly_any<XrUi::Styling::Material>> &materials);

			std::shared_ptr<XrUi::Sources::Source<size_t>> GetMaterialIndexSource();
		private:
			std::unique_ptr<XrUi::Widgets::Section> mMaterialDisplay;
			std::unique_ptr<XrUi::Widgets::Containers::FlowContainer> mMaterialsContainer;

			std::vector<Utils::poly_any<XrUi::Styling::Material>> mMaterials;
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
