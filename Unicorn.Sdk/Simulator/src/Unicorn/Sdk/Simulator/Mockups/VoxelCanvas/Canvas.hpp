#ifndef Unicorn_Sdk_Simulator_Mockups_VoxelCanvas_Canvas_hpp
#define Unicorn_Sdk_Simulator_Mockups_VoxelCanvas_Canvas_hpp

#include <unordered_map>

#include <Unicorn/Utils/Poly/poly_any.hpp>
#include <Unicorn/Utils/Geometry/grid3d.hpp>

#include <Unicorn/Xr/Sources/Source.hpp>
#include <Unicorn/Xr/Styling/Material.hpp>
#include <Unicorn/Xr/Widgets/Widget.hpp>

#include "Unicorn/Sdk/Simulator/detail/VoxelGrid.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::VoxelCanvas
{
	//! \brief Canvas for the user to paint the voxel drawing.
	class Canvas :
		public Xr::Widgets::Widget
	{
		public:
			Canvas(std::shared_ptr<Xr::Sources::Source<size_t>> materialIndexSource, const std::vector<Utils::poly_any<Xr::Styling::Material>> &materials);

			Canvas
			(
				std::shared_ptr<Xr::Sources::Source<size_t>> materialIndexSource,
				boost::qvm::vec<size_t, 3> gridSize,
				const std::vector<Utils::poly_any<Xr::Styling::Material>> &materials
			);

			virtual ~Canvas();

			size_t AddMaterial(Utils::poly_any<Xr::Styling::Material> material);
		private:
			struct GrabInfo
			{
				boost::signals2::scoped_connection MovedConnection;

				GrabInfo(boost::signals2::connection movedConnection);
			};

			std::shared_ptr<Xr::Sources::Source<size_t>> mMaterialIndexSource;

			std::shared_ptr<Utils::Geometry::grid3d<size_t>> mGrid;
			std::vector<Utils::poly_any<Xr::Styling::Material>> mPalleteMaterials;
			Ogre::SceneNode *mGridsNode;
			std::vector<detail::VoxelGrid *> mGrids;

			std::unordered_map<std::shared_ptr<Xr::Gestures::Grab>, GrabInfo> mGrabInfos;

			virtual void HandleSizeChanged(const boost::qvm::vec<Xr::Geometry::Length, 3> &oldSize, const boost::qvm::vec<Xr::Geometry::Length, 3> &newSize) override;
			virtual bool GetGrabTargetableImpl() const override;
			virtual void HandleGrabStarted(const std::shared_ptr<Xr::Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Xr::Gestures::Grab> &grab) override;

			void HandleGrabStartedOrMoved(Xr::Gestures::Grab *grab);
	};
}

#endif
