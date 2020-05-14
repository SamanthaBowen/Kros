#include "VoxelDrawingActivity.hpp"

#include <Unicorn/Utils/Poly/poly_any.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Unicorn/Sdk/Simulator/Actions/Edit.hpp"
#include "Unicorn/Sdk/Simulator/Actions/Misc.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VoxelCanvas/BrushSelector.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VoxelCanvas/Canvas.hpp"
#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

VoxelDrawingActivity::VoxelDrawingActivity(ActivityIntent intent) :
	Activity("New Voxel Drawing", WebViolet, move(intent))
{
	auto container = make_unique<LinearContainer>(DirectionSpec::Next);

	vector<poly_any<Material>> materials;

	materials.push_back(SolidColorMaterial(0.0, 0.0, 0.0));
	materials.push_back(SolidColorMaterial(1.0, 0.0, 0.0));
	materials.push_back(SolidColorMaterial(0.0, 1.0, 0.0));
	materials.push_back(SolidColorMaterial(0.0, 0.0, 1.0));

	materials.push_back(SolidColorMaterial(1.0, 1.0, 1.0));
	materials.push_back(SolidColorMaterial(1.0, 1.0, 0.0));
	materials.push_back(SolidColorMaterial(1.0, 0.0, 1.0));
	materials.push_back(SolidColorMaterial(0.0, 1.0, 1.0));

	materials.push_back
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.125, 0.125, 0.125),	// Ambient
			Color(0.125, 0.125, 0.125),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);

	materials.push_back
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.5, 0.125, 0.125),	// Ambient
			Color(1.0, 0.125, 0.125),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);

	materials.push_back
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.125, 0.5, 0.125),	// Ambient
			Color(0.125, 1.0, 0.125),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);

	materials.push_back
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.125, 0.125, 0.5),	// Ambient
			Color(0.125, 0.125, 1.0),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);

	auto pallete = make_unique<VoxelCanvas::BrushSelector>(materials);
	auto canvas = make_unique<VoxelCanvas::Canvas>(pallete->GetMaterialIndexSource(), materials);
	container->AddWidget(move(pallete));
	container->AddWidget(move(canvas));

	SetWidget(move(container));

	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
}
