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

#include "WrapperLayer.hpp"

using namespace std;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Layers;

WrapperLayer::WrapperLayer()
{
}

WrapperLayer::WrapperLayer(shared_ptr<Layer> innerLayer) :
	mInnerLayer(move(innerLayer))
{
}

shared_ptr<Layer> WrapperLayer::GetInnerLayer()
{
	return mInnerLayer;
}

void WrapperLayer::SetInnerLayer(shared_ptr<Layer> innerLayer)
{
	if (mInnerLayer != innerLayer)
	{
		mViewerRegistrations.clear();

		mInnerLayer = move(innerLayer);

		if (mInnerLayer)
		{
			GetViewers().visit_all
			(
				[this](const auto& viewer)
				{
					mViewerRegistrations.emplace(viewer, mInnerLayer->RegisterViewer(viewer));
				}
			);
		}
	}
}

LayerFrame WrapperLayer::Render(const Viewer *viewer)
{
	if (mInnerLayer)
		return mInnerLayer->Render(viewer);
	else
	{
		LayerFrame frame(viewer->GetSpace());

		for (const auto &view : viewer->GetViews())
			frame.SetViewImage(view, LayerViewImage());

		return frame;
	}
}

void WrapperLayer::HandleViewerAdded(Viewer *viewer)
{
	if (mInnerLayer)
		mViewerRegistrations.emplace(viewer, mInnerLayer->RegisterViewer(viewer));
}

void WrapperLayer::HandleViewerRemoved(Viewer *viewer)
{
	mViewerRegistrations.erase(viewer);
}
