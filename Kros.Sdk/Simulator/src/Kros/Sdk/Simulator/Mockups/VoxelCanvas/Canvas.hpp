#ifndef Kros_Sdk_Simulator_Mockups_VoxelCanvas_Canvas_hpp
#define Kros_Sdk_Simulator_Mockups_VoxelCanvas_Canvas_hpp

#include <unordered_map>

#include <Kros/Utils/Poly/poly_any.hpp>
#include <Kros/Utils/Geometry/grid3d.hpp>

#include <Kros/XrUi/Scenes/Materials/Material.hpp>
#include <Kros/XrUi/Scenes/Materials/MaterialHandle.hpp>
#include <Kros/XrUi/Sources/Source.hpp>
#include <Kros/XrUi/Widgets/Widget.hpp>

namespace Kros::Sdk::Simulator::Mockups::VoxelCanvas
{
	//! \brief Canvas for the user to paint the voxel drawing.
	class Canvas :
		public XrUi::Widgets::Widget
	{
		public:
			Canvas(std::shared_ptr<XrUi::Sources::Source<size_t>> materialIndexSource, const std::vector<Utils::poly_any<XrUi::Scenes::Material>>& materials);

			Canvas
			(
				std::shared_ptr<XrUi::Sources::Source<size_t>> materialIndexSource,
				boost::qvm::vec<size_t, 3> gridSize,
				const std::vector<Utils::poly_any<XrUi::Scenes::Material>>& materials
			);

			virtual ~Canvas();

			size_t AddMaterial(Utils::poly_any<XrUi::Scenes::Material> material);
		private:
			struct GrabInfo
			{
				boost::signals2::scoped_connection MovedConnection;

				GrabInfo(boost::signals2::connection movedConnection);
			};

			std::shared_ptr<XrUi::Sources::Source<size_t>> mMaterialIndexSource;

			std::shared_ptr<Utils::Geometry::grid3d<size_t>> mGrid;
			std::vector<XrUi::Scenes::MaterialHandle> mPalleteMaterials;
			XrUi::Scenes::DynamicMeshHandle mMesh;
			std::unique_ptr<XrUi::Scenes::MeshInstance> mMeshInstance;

			std::unordered_map<std::shared_ptr<XrUi::Gestures::Grab>, GrabInfo> mGrabInfos;

			virtual void HandleSizeChanged(const boost::qvm::vec<XrUi::Geometry::Length, 3> &oldSize, const boost::qvm::vec<XrUi::Geometry::Length, 3> &newSize) override;
			virtual bool GetGrabTargetableImpl() const override;
			virtual void HandleGrabStarted(const std::shared_ptr<XrUi::Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<XrUi::Gestures::Grab> &grab) override;
			void HandleGrabStartedOrMoved(XrUi::Gestures::Grab *grab);

			void UpdateMeshScale();
			bool GetIsVoxelOpaque(ssize_t x, ssize_t y, ssize_t z);
			void UpdateMesh();
	};
}

#endif
