#include <algorithm>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneNode.h>

#include "../../detail/Theme.hpp"
#include "Label.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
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
	mAlignmentSource
	(
		ContentAlignment
		(
			ContentAlignmentMode::HorizontalLogical,
			{{
				ContentAlignment::LinearPosition::Center,
				ContentAlignment::LinearPosition::Center,
				ContentAlignment::LinearPosition::Center
			}}
		)
	),
	mCharacterHeightSource(0.04),
	mDirectionSource(ContentDirection::LtrTtb),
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

	UpdateAlignmentAll();
	mOgreText->SetCharacterHeight(GetCharacterHeight());
	mOgreText->SetColour(Ogre::ColourValue::White);
	mOgreText->SetLineHeightRatio(1);

	// TODO: Try Get
	mOgreText->SetText(source->CanGetValue() ? utf32(source->GetValue()) : U"<unreadable source>");

	mAlignmentSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateAlignmentAll();
		}
	);

	mCharacterHeightSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			mOgreText->SetCharacterHeight(*n);
			UpdateOverflow();
		}
	);

	mDirectionSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			// TODO: Set Direction in MovableText.
			UpdateAlignmentAll();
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

ContentAlignment Label::GetAlignment() const
{
	return mAlignmentSource.GetValue();
}

void Label::SetAlignment(const ContentAlignment &alignment)
{
	mAlignmentSource.SetValue(alignment);
}

double Label::GetCharacterHeight() const
{
	return mCharacterHeightSource.GetValue();
}

void Label::SetCharacterHeight(double characterHeight)
{
	mCharacterHeightSource.SetValue(characterHeight);
}

ContentDirection Label::GetDirection() const
{
	return mDirectionSource.GetValue();
}

void Label::SetDirection(const ContentDirection &direction)
{
	mDirectionSource.SetValue(direction);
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
		UpdateAlignmentExternalOnly();
		UpdateOverflow();
	}
}

void Label::HandleValueChanged(boost::optional<const Utils::Text::utf8 &> value)
{
	mOgreText->SetText(value ? utf32(*value) : U"<unreadable source>");
	UpdateOverflow();
}

void Label::HandleSizeChanged(const vec<double, 3> &size)
{
	UpdateAlignmentExternalOnly();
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

void Label::UpdateAlignmentAll()
{
	auto vec = mAlignmentSource.GetValue().GetXYZ(mDirectionSource.GetValue());

	mOgreText->SetAlignment(Ogre::Vector2(X(vec), Y(vec)));

	if (auto sceneNode = GetSceneNode())
		sceneNode->setPosition(X(GetSize())/2 * X(vec), Y(GetSize())/2 * Y(vec), Z(GetSize())/2 * Z(vec));
}

void Label::UpdateAlignmentExternalOnly()
{
	auto vec = mAlignmentSource.GetValue().GetXYZ(mDirectionSource.GetValue());

	if (auto sceneNode = GetSceneNode())
		sceneNode->setPosition(X(GetSize())/2 * X(vec), Y(GetSize())/2 * Y(vec), Z(GetSize())/2 * Z(vec));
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
