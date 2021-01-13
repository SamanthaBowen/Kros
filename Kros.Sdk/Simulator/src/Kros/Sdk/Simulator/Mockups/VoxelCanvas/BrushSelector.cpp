#include "BrushSelector.hpp"

#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>
#include <Unicorn/Xr/Sources/StorageSource.hpp>
#include <Unicorn/Xr/Widgets/Features/ToggleButton.hpp>

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups::VoxelCanvas;

BrushSelector::BrushSelector(const vector<poly_any<Material>> &materials) :
	WrapperWidget("Brush Selector"),
	mMaterials(materials),
	mMaterialIndexSource(make_shared<StorageSource<size_t>>(0))
{
	mMaterialDisplay = make_unique<Section>();
	mMaterialDisplay->SetSize(7*cm, 1*cm, 1*cm);

	mMaterialsContainer = make_unique<FlowContainer>();
	mMaterialsContainer->AddWidgetUnowned(mMaterialDisplay);

	for (size_t i = 0; i < mMaterials.size() + 1; ++i)
		AddMaterialButton(i);

	//mInnerWidget->AddWidgetUnowned(mMaterialDisplay);
	mInnerWidget->AddWidgetUnowned(mMaterialsContainer);

	SetMaterial(0);
}

void BrushSelector::AddMaterialButton(size_t materialIndex)
{
	auto materialButton =
		make_unique<ToggleButton>
		(
			"Material Button",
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

		demoSection->SetSpecifiedStyle(StyleBlock { ModelStyleSpec { MaterialSpec::Unspecified, mMaterials[materialIndex - 1] } });
		materialButton->SetFaceWidget(move(demoSection));
	}

	mMaterialsContainer->AddWidget(move(materialButton));
}

void BrushSelector::SetMaterial(size_t materialIndex)
{
	constexpr auto Clear = SolidColorMaterialSpec(Colora(0, 0, 0, 0));

	mMaterialIndexSource->SetValue(materialIndex);

	if (materialIndex == 0)
		mMaterialDisplay->SetSpecifiedStyle(StyleBlock { ModelStyleSpec { MaterialSpec::Unspecified, SolidColorMaterial(Clear) } });
	else
		mMaterialDisplay->SetSpecifiedStyle(StyleBlock { ModelStyleSpec { MaterialSpec::Unspecified, mMaterials[materialIndex - 1] } });
}
