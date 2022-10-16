#include "VoxelDrawingActivity.hpp"

#include <Kros/Utils/Poly/poly_any.hpp>
#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include "Kros/Sdk/Simulator/Actions/Edit.hpp"
#include "Kros/Sdk/Simulator/Actions/Misc.hpp"
#include "Kros/Sdk/Simulator/Mockups/VoxelCanvas/BrushSelector.hpp"
#include "Kros/Sdk/Simulator/Mockups/VoxelCanvas/Canvas.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;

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

	materials.push_back(SolidColorMaterial(0.5, 0.5, 0.5));
	materials.push_back(SolidColorMaterial(0.5, 0.0, 0.0));
	materials.push_back(SolidColorMaterial(0.0, 0.5, 0.0));
	materials.push_back(SolidColorMaterial(0.0, 0.0, 0.5));

	/*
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
	*/

	auto pallete = make_unique<VoxelCanvas::BrushSelector>(materials);
	auto canvas = make_unique<VoxelCanvas::Canvas>(pallete->GetMaterialIndexSource(), materials);
	container->AddWidget(move(pallete));
	container->AddWidget(move(canvas));

	SetWidget(move(container));

	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
}
