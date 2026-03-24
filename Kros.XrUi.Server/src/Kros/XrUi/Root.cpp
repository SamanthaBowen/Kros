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

#include "Root.hpp"

#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "XrUiSession.hpp"
#include "detail/Theme.hpp"
#include "Gestures/Gesture.hpp"

using namespace std;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;

Root::Root() :
	StylableEntity("Root"),
	mStylesheetSpecified(Stylesheet::CreateDefaultStylesheet()),
	// TODO: Can we get away with bypassing the lock for Theme?
	mTheme(&Theme::GetInstance())
{
	mRoot = this;
	XrUiSession::GetInstance().GetOgreSceneManager()->getRootSceneNode()->addChild(mSceneNode);

	// This call is necessary, otherwise, the cached EffectiveIsPresented, would remain false as if this were a root-less entity.
	UpdateEffectiveIsPresented(true);

	InvalidateStylesheets();

	AddParentChangedHandler
	(
		[](auto &&o, auto &&n)
		{
			if (n)
				throw logic_error("Root can not have a parent.");
		}
	);
}

Root::~Root()
{
}

shared_ptr<Stylesheet> Root::GetSpecifiedStylesheet() const
{
	return mStylesheetSpecified;
}

void Root::SetSpecifiedStylesheet(shared_ptr<Stylesheet> stylesheet)
{
	const auto oldStylesheet = exchange(mStylesheetSpecified, move(stylesheet));

	InvalidateStylesheets();

	OnStylesheetChanged(oldStylesheet, mStylesheetSpecified);
}

/*
Style Root::GetEffectiveStyle() const
{
	return Style(mStylesheetSpecified->GetRootCascadedBlock());
}
*/

const Theme &Root::GetTheme() const
{
	return *mTheme;
}

void Root::InjectGesture(shared_ptr<Gesture> gesture)
{
	if (gesture->GetIsMade())
	{
		gesture->mRoot = this;
		gesture->InjectInto(this);
	}
}

void Root::OnStylesheetChanged(const shared_ptr<Stylesheet> &oldStylesheet, const shared_ptr<Stylesheet> &newStylesheet)
{
	// TODO: Invoke events.
}

void Root::AddLayerPreview(LayerPreview *layerPreview)
{
	if (!mLayerPreviews.count(layerPreview))
	{
		mLayerPreviews.insert(layerPreview);
		mLayerPreviewAdded(layerPreview);
	}
}

void Root::RemoveLayerPreview(LayerPreview *layerPreview)
{
	if (mLayerPreviews.count(layerPreview))
	{
		mLayerPreviews.erase(layerPreview);
		mLayerPreviewRemoved(layerPreview);
	}
}
