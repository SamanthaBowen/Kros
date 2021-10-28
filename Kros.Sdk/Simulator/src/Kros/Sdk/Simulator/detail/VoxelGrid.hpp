#ifndef Kros_Sdk_Simulator_detail_VoxelGrid_hpp
#define Kros_Sdk_Simulator_detail_VoxelGrid_hpp

#include <memory>
#include <string>
#include <Kros/Utils/Geometry/grid3d.hpp>
#include <Kros/Utils/Poly/poly_any.hpp>

#include <OgreSimpleRenderable.h>
#include <OgreRenderOperation.h>

#include <Kros/XrUi/Scenes/Materials/Material.hpp>

namespace Kros::Sdk::Simulator::detail
{
	class VoxelGrid :
		public Ogre::SimpleRenderable
	{
		public:
			VoxelGrid(std::shared_ptr<const Utils::Geometry::grid3d<size_t>> grid, size_t pallete);

			void SetMaterial(Utils::poly_any<XrUi::Scenes::Material> material);
			void UpdateGrid();
		protected:
			virtual void getRenderOperation(Ogre::RenderOperation& op) override;
			virtual Ogre::Real getSquaredViewDepth(const Ogre::Camera *cam) const override;
			virtual Ogre::Real getBoundingRadius() const override;
		private:
			std::shared_ptr<const Utils::Geometry::grid3d<size_t>> mGrid;
			size_t mPallete;
			bool mRenderOpInvalidated;

			bool GetIsVoxelOpaque(ssize_t x, ssize_t y, ssize_t z);
			void UpdateRenderOp();
	};
}

#endif
