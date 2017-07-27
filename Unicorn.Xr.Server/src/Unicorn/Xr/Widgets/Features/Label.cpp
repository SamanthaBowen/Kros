#include <algorithm>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneNode.h>

#include "Label.hpp"
#include "detail/SourceTextIterator.hpp"
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::detail;
using namespace Unicorn::Xr::Widgets::Features::Sources;

Label::Label() :
	Label("Label")
{
}

Label::Label(const utf8 &name) :
	Label(name, u8"Unicorn XR ÿΔא")
{
}

Label::Label(const utf8 &name, const shared_ptr<Source<utf8>> &source) :
	TextFeature(name, source),
	mOgreText(make_unique<MovableText>()),
	mInnerSceneNode(nullptr),
	mAlignmentSource
	(
		ContentAlignment
		(
			ContentAlignmentMode::HorizontalLogical,
			{{
				ContentLinearPosition::Center,
				ContentLinearPosition::Center,
				ContentLinearPosition::Center
			}}
		)
	),
	mIsAutoSizedArea(false),
	mIsAutoSizedDepth(true),
	mCharacterHeightSource(0.04),
	mTextFlowSource(ContentFlow::LtrTtb),
	mOverflowModeSource(OverflowMode::Scale)
{
	SetSize(0.5, 0.5, 0);
	UpdateAutoSizing();

	UpdateAlignmentAll();
	mOgreText->SetCharacterHeight(GetCharacterHeight());
	mOgreText->SetColour(Ogre::ColourValue::White);
	mOgreText->SetLineHeightRatio(1);

	mOgreText->SetText(boost::optional<utf32>(source->TryGetValue()).value_or(U"<unreadable source>"));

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

	mTextFlowSource.AddValueChangedHandler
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

Label::Label(const utf8 &name, const utf8 &value) :
	Label(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

Label::Label(const utf8 &name, const utf32 &value) :
	Label(name, utf8(value))
{
}

bool Label::GetIsAutoSizedArea() const
{
	return mIsAutoSizedArea;
}

void Label::SetIsAutoSizedArea(bool autoSizedArea)
{
	mIsAutoSizedArea = autoSizedArea;
	UpdateAutoSizing();
}

bool Label::GetIsAutoSizedDepth() const
{
	return mIsAutoSizedDepth;
}

void Label::SetIsAutoSizedDepth(bool autoSizedDepth)
{
	mIsAutoSizedDepth = autoSizedDepth;
	UpdateAutoSizing();
}

any_text_iterator Label::GetCaretTextPosition(const vec<double, 3> &spacePosition)
{
	if (mInnerSceneNode)
	{
		Ogre::Vector3 spacePositionOgre(X(spacePosition), Y(spacePosition), Z(spacePosition));
		spacePositionOgre -= mInnerSceneNode->getPosition();
		spacePositionOgre /= mInnerSceneNode->getScale();

		pair<size_t, size_t> lineAndLineChar = mOgreText->GetCaretLineAndLineChar(spacePositionOgre);

		return
			SourceTextIterator<utf8>(GetWrapperSource())
				.offset(segment_type::Line, lineAndLineChar.first)
				.offset(segment_type::Character, lineAndLineChar.second);
	}
	else
		return SourceTextIterator<utf8>(GetWrapperSource());
}

vec<double, 3> Label::GetCaretSpacePosition(const any_text_iterator &textPosition) const
{
	if (!mInnerSceneNode)
		return {0.0, 0.0, 0.0};

	Ogre::Vector3 resultOgre;

	if (mOgreText->GetMutliline())
	{
		auto lineStart = textPosition;
		lineStart.align(segment_type::Line);

		resultOgre =
			mOgreText->GetCaretPosition
			(
				textPosition.get_line_index(),
				textPosition.get_linechar_index(),
				lineStart.get_line().to_utf32()
			);
	}
	else
	{
		resultOgre =
			mOgreText->GetCaretPosition
			(
				0,
				textPosition.get_character_index(),
				utf32(GetValue())
			);
	}

	resultOgre *= mInnerSceneNode->getScale();
	resultOgre += mInnerSceneNode->getPosition();

	vec<double, 3> result;

	X(result) = resultOgre.x;
	Y(result) = resultOgre.y;
	Z(result) = resultOgre.z;

	return result;
}

double Label::GetFontSize(const any_text_iterator &textPosition) const
{
	return GetCharacterHeight() * (mInnerSceneNode ? mInnerSceneNode->getScale().y : 1.0);
}

ContentFlow Label::GetTextDirectionAt(const any_text_iterator &textPosition) const
{
	return ContentFlow::LtrTtb;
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

ContentFlow Label::GetSpecifiedTextFlow() const
{
	return mTextFlowSource.GetValue();
}

ContentFlow Label::GetTextFlow() const
{
	// TODO: Calcuate.
	return GetSpecifiedTextFlow();
}

void Label::SetTextFlow(const ContentFlow &textFlow)
{
	mTextFlowSource.SetValue(textFlow);
}

Label::OverflowMode Label::GetOverflowMode() const
{
	return mOverflowModeSource.GetValue();
}

void Label::SetOverflowMode(OverflowMode overflowMode)
{
	mOverflowModeSource.SetValue(overflowMode);
}

void Label::HandleSceneChanged()
{
	mInnerSceneNode = GetSceneNode()->createChildSceneNode();
	mInnerSceneNode->attachObject(mOgreText.get());
	UpdateAlignmentExternalOnly();
	UpdateOverflow();
}

void Label::HandleValueChanged(boost::optional<const Utils::Text::utf8 &> oldValue, boost::optional<const Utils::Text::utf8 &> newValue)
{
	TextFeature::HandleValueChanged(oldValue, newValue);

	mOgreText->SetText(newValue ? utf32(*newValue) : U"<unreadable source>");
	UpdateOverflow();
}

void Label::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	if (oldSize != newSize)
	{
		UpdateAlignmentExternalOnly();
		UpdateOverflow();
	}
}

void Label::HandleThemeChanged()
{
	if (auto font = GetTheme()->GetFont())
	{
		mOgreText->SetFont(font);
		UpdateOverflow();
	}
}

bool Label::IsWritable() const
{
	return false;
}

void Label::UpdateAlignmentAll()
{
	auto vec = mAlignmentSource.GetValue().GetXYZ(mTextFlowSource.GetValue());

	mOgreText->SetAlignment(Ogre::Vector2(X(vec), Y(vec)));

	if (GetSceneNode())
		mInnerSceneNode->setPosition(X(GetSize())/2 * X(vec), Y(GetSize())/2 * Y(vec), Z(GetSize())/2 * Z(vec));
}

void Label::UpdateAlignmentExternalOnly()
{
	auto vec = mAlignmentSource.GetValue().GetXYZ(mTextFlowSource.GetValue());

	if (GetSceneNode())
		mInnerSceneNode->setPosition(X(GetSize())/2 * X(vec), Y(GetSize())/2 * Y(vec), Z(GetSize())/2 * Z(vec));
}

void Label::UpdateAutoSizing()
{
	SetAutoSizing(mIsAutoSizedArea, mIsAutoSizedArea, mIsAutoSizedDepth);
}

void Label::UpdateOverflow()
{
	if (mOverflowModeSource.GetValue() == OverflowMode::Scale)
	{
		if (GetSceneNode())
		{
			SetPreferredSize(mOgreText->GetMaxWidth(), mOgreText->GetMaxHeight(), GetTheme()->GetCaretDepth());

			auto size = GetSize();

			mInnerSceneNode->setScale
			(
				min(1.0, X(size)/mOgreText->GetMaxWidth()),
				min(1.0, Y(size)/mOgreText->GetMaxHeight()),
				1
			);

			UpdateCarets();
		}
	}
}
