#include "Root.hpp"

#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "XrUiSession.hpp"
#include "Gestures/Gesture.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

Root::Root() :
	StylableEntity("Root"),
	mStylesheetSpecified(Stylesheet::CreateDefaultStylesheet()),
	// TODO: Can we get away with bypassing the lock for Theme?
	mTheme(XrUiSession::GetInstance().GetOgreSceneManager().get())
{
	XrUiSession::GetInstance().GetOgreSceneManager()->getRootSceneNode()->addChild(mSceneNode);

	// This call is necessary, otherwise, the cached EffectiveIsPresented, would remain false as if this were a root-less entity.
	UpdateEffectiveIsPresented();

	UpdateEffectiveStyle();

	AddParentChangedHandler
	(
		[](auto &&o, auto &&n)
		{
			if (n)
				throw logic_error("Root can not have a parent.");
		}
	);
}

shared_ptr<Stylesheet> Root::GetSpecifiedStylesheet() const
{
	return mStylesheetSpecified;
}

void Root::SetSpecifiedStylesheet(shared_ptr<Stylesheet> stylesheet)
{
	const auto oldStylesheet = exchange(mStylesheetSpecified, move(stylesheet));

	UpdateEffectiveStyle();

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
	return mTheme;
}

void Root::InjectGesture(shared_ptr<Gesture> gesture)
{
	if (gesture->GetIsMade())
		gesture->InjectInto(this);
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
