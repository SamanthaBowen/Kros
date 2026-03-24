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

#include "BrushSelector.hpp"

#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Sources/StorageSource.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups::VoxelCanvas;

BrushSelector::BrushSelector(const vector<poly_any<Material>> &materials) :
	WrapperWidget("Brush Selector"),
	mMaterials(materials),
	mMaterialIndexSource(make_shared<StorageSource<size_t>>(0))
{
	mMaterialDisplay = make_unique<Section>("Material Display");
	mMaterialDisplay->SetSpecifiedSize(7*cm, 1*cm, 1*cm);

	mMaterialsContainer = make_unique<Grid2dContainer>();
	//mMaterialsContainer->AddWidgetUnowned(mMaterialDisplay);

	for (size_t i = 0; i < mMaterials.size() + 1; ++i)
		AddMaterialButton(i);

	mInnerWidget->AddWidgetUnowned(mMaterialDisplay);
	mInnerWidget->AddWidgetUnowned(mMaterialsContainer);

	SetMaterial(0);
}

void BrushSelector::AddMaterialButton(size_t materialIndex)
{
	auto materialButton =
		make_unique<ToggleButton>
		(
			"Material Button " + to_string(materialIndex),
			make_shared<PropertySource<bool>>
			(
				[this, materialIndex]() { return mMaterialIndexSource->GetValue() == materialIndex; },
				[this, materialIndex](const bool &value)
				{
					if (value)
						SetMaterial(materialIndex);
					else if (mMaterialIndexSource->GetValue() == materialIndex)
						SetMaterial(0);
				},
				[this, materialIndex](auto &&handler)
				{
					return
						mMaterialIndexSource->AddValueChangedHandler
						(
							[materialIndex, handler { std::move(handler) }]
							(const optional<size_t> &o, const optional<size_t> &n)
							{
								handler(o == materialIndex, n == materialIndex);
							}
						);
				}
			)
		);

	if (materialIndex != 0)
	{
		auto demoSection = make_unique<Section>();

		// TODO: Should Sections always default to Size = ratio(1)?
		demoSection->SetSpecifiedStyle
		(
			StyleBlock
			{
				LayoutStyleSpec { SizeLengthContainerRatio(1) },
				ModelStyleSpec { MaterialSpec::Unspecified, mMaterials[materialIndex - 1] }
			}
		);

		materialButton->SetFaceWidget(move(demoSection));
	}

	mMaterialsContainer->AddWidget(move(materialButton), { materialIndex % 2, materialIndex / 2 });
}

void BrushSelector::SetMaterial(size_t materialIndex)
{
	constexpr auto Clear = Colora(0, 0, 0, 0);

	mMaterialIndexSource->SetValue(materialIndex);

	poly_any<Material> material;

	if (materialIndex == 0)
		material = SolidColorMaterial(Clear);
	else
		material = mMaterials[materialIndex - 1];

	mMaterialDisplay->SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec { PhysicalSizeSpec { 7*cm, 1*cm, 1*cm } },
			ModelStyleSpec { MaterialSpec::Unspecified, move(material) }
		}
	);
}
