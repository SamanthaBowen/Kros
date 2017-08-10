#include "Label.hpp"

#include <algorithm>
#include <limits>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneNode.h>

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

BasicTextFeature::BasicTextFeature(const utf8 &name) :
	BasicTextFeature(name, u8"Unicorn XR ÿΔא")
{
}

BasicTextFeature::BasicTextFeature(const utf8 &name, const shared_ptr<Source<utf8>> &source) :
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
	mCharacterHeightSource(0.04),
	mTextFlowSource(ContentFlow::LtrTtb),
	mOverflowModeSource(OverflowMode::Scale)
{
	UpdateAlignmentAll();
	mOgreText->SetCharacterHeight(GetCharacterHeight());
	mOgreText->SetColour(Ogre::ColourValue::White);
	mOgreText->SetLineHeightRatio(1);

	mOgreText->SetText(boost::optional<utf32>(TryGetValue()).value_or(U"<unreadable source>"));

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

BasicTextFeature::BasicTextFeature(const utf8 &name, const utf8 &value) :
	BasicTextFeature(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

BasicTextFeature::BasicTextFeature(const utf8 &name, const utf32 &value) :
	BasicTextFeature(name, utf8(value))
{
}

any_text_iterator BasicTextFeature::GetCaretTextPosition(const vec<double, 3> &spacePosition)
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

vec<double, 3> BasicTextFeature::GetCaretSpacePosition(const any_text_iterator &textPosition) const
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

double BasicTextFeature::GetFontSize(const any_text_iterator &textPosition) const
{
	return GetCharacterHeight() * (mInnerSceneNode ? mInnerSceneNode->getScale().y : 1.0);
}

ContentFlow BasicTextFeature::GetTextDirectionAt(const any_text_iterator &textPosition) const
{
	return ContentFlow::LtrTtb;
}

ContentAlignment BasicTextFeature::GetAlignment() const
{
	return mAlignmentSource.GetValue();
}

void BasicTextFeature::SetAlignment(const ContentAlignment &alignment)
{
	mAlignmentSource.SetValue(alignment);
}

double BasicTextFeature::GetCharacterHeight() const
{
	return mCharacterHeightSource.GetValue();
}

void BasicTextFeature::SetCharacterHeight(double characterHeight)
{
	mCharacterHeightSource.SetValue(characterHeight);
}

ContentFlow BasicTextFeature::GetSpecifiedTextFlow() const
{
	return mTextFlowSource.GetValue();
}

ContentFlow BasicTextFeature::GetTextFlow() const
{
	// TODO: Calcuate.
	return GetSpecifiedTextFlow();
}

void BasicTextFeature::SetTextFlow(const ContentFlow &textFlow)
{
	mTextFlowSource.SetValue(textFlow);
}

Label::OverflowMode BasicTextFeature::GetOverflowMode() const
{
	return mOverflowModeSource.GetValue();
}

void BasicTextFeature::SetOverflowMode(OverflowMode overflowMode)
{
	mOverflowModeSource.SetValue(overflowMode);
}

void BasicTextFeature::HandleSceneChanged()
{
	mInnerSceneNode = GetSceneNode()->createChildSceneNode();
	mInnerSceneNode->attachObject(mOgreText.get());
	UpdateAlignmentExternalOnly();
	UpdateOverflow();
}

void BasicTextFeature::HandleValueChanged(boost::optional<const Utils::Text::utf8 &> oldValue, boost::optional<const Utils::Text::utf8 &> newValue)
{
	TextFeature::HandleValueChanged(oldValue, newValue);

	mOgreText->SetText(newValue ? utf32(*newValue) : U"<unreadable source>");
	UpdateOverflow();
}

void BasicTextFeature::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	if (oldSize != newSize)
	{
		UpdateAlignmentExternalOnly();
		UpdateOverflow();
	}
}

void BasicTextFeature::HandleThemeChanged()
{
	if (auto font = GetTheme()->GetFont())
	{
		mOgreText->SetFont(font);
		UpdateOverflow();
	}
}

void BasicTextFeature::UpdateAlignmentAll()
{
	auto vec = mAlignmentSource.GetValue().GetXYZ(mTextFlowSource.GetValue());

	mOgreText->SetAlignment(Ogre::Vector2(X(vec), Y(vec)));

	if (GetSceneNode())
		mInnerSceneNode->setPosition(X(GetSize())/2 * X(vec), Y(GetSize())/2 * Y(vec), Z(GetSize())/2 * Z(vec));
}

void BasicTextFeature::UpdateAlignmentExternalOnly()
{
	auto vec = mAlignmentSource.GetValue().GetXYZ(mTextFlowSource.GetValue());

	if (GetSceneNode())
		mInnerSceneNode->setPosition(X(GetSize())/2 * X(vec), Y(GetSize())/2 * Y(vec), Z(GetSize())/2 * Z(vec));
}

void BasicTextFeature::UpdateOverflow()
{
	if (mOverflowModeSource.GetValue() == OverflowMode::Scale)
	{
		if (GetSceneNode())
		{
			double caretDepth = GetTheme()->GetCaretDepth();
			double infinity = numeric_limits<double>::infinity();

			SetMinimumSize(0.0, 0.0, caretDepth);
			SetPreferredSize(mOgreText->GetMaxWidth(), mOgreText->GetMaxHeight(), caretDepth);
			SetMaximumSize(infinity, infinity, caretDepth);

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
