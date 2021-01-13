#ifndef Unicorn_Sdk_Simulator_detail_VoxelGrid_hpp
#define Unicorn_Sdk_Simulator_detail_VoxelGrid_hpp

#include <memory>
#include <string>
#include <Unicorn/Utils/Geometry/grid3d.hpp>

#include <OgreSimpleRenderable.h>
#include <OgreRenderOperation.h>

namespace Unicorn::Sdk::Simulator::detail
{
	class VoxelGrid :
		public Ogre::SimpleRenderable
	{
		public:
			VoxelGrid(std::shared_ptr<const Utils::Geometry::grid3d<size_t>> grid, size_t pallete);

			void SetMaterial(Ogre::MaterialPtr material);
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
