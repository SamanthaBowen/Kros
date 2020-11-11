#ifndef Unicorn_Sdk_Simulator_Mockups_VoxelCanvas_BrushSelector_hpp
#define Unicorn_Sdk_Simulator_Mockups_VoxelCanvas_BrushSelector_hpp

#include <Unicorn/Xr/Sources/Source.hpp>
#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/WrapperWidget.hpp>
#include <Unicorn/Xr/Widgets/Containers/FlowContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::VoxelCanvas
{
	//! \brief Pallete from which user can select the active brush material.
	class BrushSelector :
		public Xr::Widgets::WrapperWidget<Xr::Widgets::Containers::LinearContainer>
	{
		public:
			BrushSelector(const std::vector<Utils::poly_any<Xr::Styling::Material>> &materials);

			std::shared_ptr<Xr::Sources::Source<size_t>> GetMaterialIndexSource();
		private:
			std::unique_ptr<Xr::Widgets::Section> mMaterialDisplay;
			std::unique_ptr<Xr::Widgets::Containers::FlowContainer> mMaterialsContainer;

			std::vector<Utils::poly_any<Xr::Styling::Material>> mMaterials;
			std::shared_ptr<Xr::Sources::Source<size_t>> mMaterialIndexSource;

			void AddMaterialButton(size_t materialIndex);

			void SetMaterial(size_t materialIndex);
	};

	inline std::shared_ptr<Xr::Sources::Source<size_t>> BrushSelector::GetMaterialIndexSource()
	{
		return mMaterialIndexSource;
	}
}

#endif
