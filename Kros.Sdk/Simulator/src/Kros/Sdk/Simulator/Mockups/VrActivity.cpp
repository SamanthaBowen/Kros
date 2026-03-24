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

#include "VrActivity.hpp"

#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Widgets/Containers/FilledContainer.hpp>

using namespace std;

using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

using namespace Kros::Sdk::Simulator::Mockups;

VrActivity::VrActivity(utf8 title, Color accentColor, ActivityIntent intent, shared_ptr<Layer> layer) :
	Activity(move(title), accentColor, move(intent)),
	mLayer(move(layer)),
	mLayerPreview(make_unique<LayerPreview>()),
	mIsFullspace(false)
{
	// TODO: Stylesheet LayerPreview preferred size.
	mLayerPreview->SetSpecifiedSize(16*cm, 16*cm, 1*cm);

	// HACK: This lets us get around not being able to set the size when Window wants to not use manual sizing.
	SetWidget(make_unique<FilledContainer>(mLayerPreview.get()));

	mLayerPreview->SetLayer(mLayer);

	mWindowChangedConnection =
		AddWindowChangedHandler
		(
			[this](ActivityWindow *oldWindow, ActivityWindow *newWindow)
			{
				const auto oldViewer = oldWindow ? oldWindow->GetStation()->GetViewer() : nullptr;
				const auto newViewer = newWindow ? newWindow->GetStation()->GetViewer() : nullptr;

				if (mIsFullspace)
				{
					if (oldViewer)
						oldViewer->SetVrFullspaceActivity(nullptr);

					if (newViewer)
						newViewer->SetVrFullspaceActivity(this);
				}
			}
		);
}

VrActivity::~VrActivity()
{
	SetIsFullspace(false);
}

shared_ptr<Layer> VrActivity::GetLayer()
{
	return mLayer;
}

bool VrActivity::GetIsFullspace() const
{
	return mIsFullspace;
}

void VrActivity::SetIsFullspace(bool isFullspace)
{
	if (mIsFullspace != isFullspace)
	{
		mIsFullspace = isFullspace;

		if (const auto window = GetWindow())
		{
			if (mIsFullspace)
			{
				mLayerPreview->SetSpecifiedIsPresented(false);
				mLayerPreview->SetLayer(nullptr);

				if (const auto viewer = window->GetStation()->GetViewer())
					viewer->SetVrFullspaceActivity(this);
			}
			else
			{
				if (const auto viewer = window->GetStation()->GetViewer())
					viewer->SetVrFullspaceActivity(nullptr);

				mLayerPreview->SetLayer(mLayer);
				mLayerPreview->SetSpecifiedIsPresented(true);
			}
		}
	}
}
