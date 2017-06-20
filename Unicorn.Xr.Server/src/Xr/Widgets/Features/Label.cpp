#include <algorithm>

#include <OgreSceneNode.h>

#include "../../detail/Theme.hpp"
#include "Label.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;

Label::Label() :
	Label("Label")
{
}

Label::Label(const string &name) :
	Label(name, U"Unicorn XR ÿΔא")
{
}

Label::Label(const std::string &name, const shared_ptr<Source<utf8>> &source) :
	Feature(name, source),
	mOgreText(make_unique<MovableText>()),
	mCharacterHeightSource(0.04),
	mOverflowModeSource(OverflowMode::Scale)
{
	mValueChangedConnection =
		AddValueChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				HandleValueChanged(n);
			}
		);

	mSizeChangedConnection =
		AddSizeChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				HandleSizeChanged(n);
			}
		);

	mThemeChangedConnection =
		AddThemeChangedHandler
		(
			[this]()
			{
				HandleThemeChanged(GetTheme());
			}
		);

	mOgreText->SetAlignment(Ogre::Vector2(0, 0));
	mOgreText->SetCharacterHeight(GetCharacterHeight());
	mOgreText->SetColour(Ogre::ColourValue::White);
	mOgreText->SetLineHeightRatio(1);

	// TODO: Try Get
	mOgreText->SetText(source->CanGetValue() ? utf32(source->GetValue()) : U"<unreadable source>");

	mCharacterHeightSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			mOgreText->SetCharacterHeight(*n);
			UpdateOverflow();
		}
	);

	mOverflowModeSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateOverflow();
		}
	);
}

Label::Label(const string &name, const utf8 &value) :
	Label(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

Label::Label(const string &name, const utf32 &value) :
	Label(name, utf8(value))
{
}

double Label::GetCharacterHeight() const
{
	return mCharacterHeightSource.GetValue();
}

void Label::SetCharacterHeight(double characterHeight)
{
	mCharacterHeightSource.SetValue(characterHeight);
}

Label::OverflowMode Label::GetOverflowMode() const
{
	return mOverflowModeSource.GetValue();
}

void Label::SetOverflowMode(OverflowMode overflowMode)
{
	mOverflowModeSource.SetValue(overflowMode);
}

void Label::UpdateSceneNode()
{
	if (auto sceneNode = GetSceneNode())
	{
		sceneNode->attachObject(mOgreText.get());
		UpdateOverflow();
	}
}

void Label::HandleValueChanged(const boost::optional<utf8> &value)
{
	mOgreText->SetText(value ? utf32(*value) : U"<unreadable source>");
	UpdateOverflow();
}

void Label::HandleSizeChanged(const vec<double, 3> &size)
{
	UpdateOverflow();
}

void Label::HandleThemeChanged(Theme *theme)
{
	if (theme)
	{
		mOgreText->SetFont(theme->GetFont());
		UpdateOverflow();
	}
}

void Label::UpdateOverflow()
{
	if (mOverflowModeSource.GetValue() == OverflowMode::Scale)
	{
		if (auto sceneNode = GetSceneNode())
		{
			auto size = GetSize();

			sceneNode->setScale
			(
				min(1.0, X(size)/mOgreText->GetMaxWidth()),
				min(1.0, Y(size)/mOgreText->GetMaxHeight()),
				1
			);
		}
	}
}
