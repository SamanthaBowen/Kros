#include "BasicTextFeature.hpp"

#include <algorithm>
#include <limits>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneNode.h>

#include "detail/SourceTextIterator.hpp"
#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::detail;

BasicTextFeature::BasicTextFeature(const utf8 &name) :
	BasicTextFeature(name, u8"Unicorn XR ÿΔא")
{
}

BasicTextFeature::BasicTextFeature(const utf8 &name, const utf8 &value) :
	BasicTextFeature(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

BasicTextFeature::BasicTextFeature(const utf8 &name, const utf32 &value) :
	BasicTextFeature(name, utf8(value))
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
	mCharacterHeightSource
	(
		// TODO: ThemeDefaultUserOverridableSource
		make_shared<PropertySource<double>>
		(
			[this]() { return GetTheme()->GetTextHeight(); },
			nullptr,
			[this](auto &&handler)
			{
				return
					AddThemeChangedHandler
					(
						[this, handler]
						()// TODO: (auto &&oldTheme, auto &&newTheme)
						{
							// TODO: h(oldTheme->GetTextHeight(), newTheme->GetTextHeight());
							handler(GetTheme()->GetTextHeight(), GetTheme()->GetTextHeight());
						}
					);
			}
		)
	),
	mTextFlowSource(ContentFlow::LtrTtb),
	mOverflowModeSource(OverflowMode::Scale)
{
	UpdateAlignmentAll();

	// TODO: mOgreText might get deleted by RemoveChild. Compensate.
	mOgreText->SetCharacterHeight(GetCharacterHeight());
	mOgreText->SetColour(Ogre::ColourValue::White);
	mOgreText->SetLineHeightRatio(1);

	mOgreText->SetText(optional<utf32>(TryGetValue()).value_or(U"<unreadable source>"));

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

shared_ptr<Source<double>> BasicTextFeature::GetCharacterHeightSource()
{
	return mCharacterHeightSource.GetInnerSource();
}

void BasicTextFeature::SetCharacterHeightSource(const shared_ptr<Source<double>> &source)
{
	mCharacterHeightSource.SetInnerSource(source);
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

BasicTextFeature::OverflowMode BasicTextFeature::GetOverflowMode() const
{
	return mOverflowModeSource.GetValue();
}

void BasicTextFeature::SetOverflowMode(OverflowMode overflowMode)
{
	mOverflowModeSource.SetValue(overflowMode);
}

void BasicTextFeature::MoveCaret(const shared_ptr<TextCaret> &caret, ContentDirection direction, TextUnit unit)
{
	auto textPosition = caret->GetTextPosition();

	switch (direction.Axis)
	{
		case ContentAxis::LogicalPrimary:
			switch (unit)
			{
				case TextUnit::Character:
					textPosition.offset(segment_type::Character, char(direction.LinearDirection));
					break;
				case TextUnit::Page:
					throw logic_error("Not yet implemented. Sorry!");
					break;
				case TextUnit::Document:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							textPosition.align(segment_type::Line);
							break;
						case ContentLinearDirection::Increasing:
							textPosition.align(segment_type::Line).offset
							(
								segment_type::Character,
								textPosition.get_line().length(segment_type::Character)
							);
							break;
						case ContentLinearDirection::Auto:
							throw invalid_argument("Auto Linear Direction makes no sense for Caret movement.");
							break;
					}
					break;
			}
			break;
		case ContentAxis::LogicalSecondary:
			switch (unit)
			{
				case TextUnit::Character:
					{
						auto lineIndex = textPosition.get_line_index();

						if (lineIndex == 0 && direction.LinearDirection == ContentLinearDirection::Decreasing)
							textPosition = Begin();
						else
						{
							auto linechar = textPosition.get_linechar_index();
							textPosition
								.align(segment_type::Line)
								.offset(segment_type::Line, char(direction.LinearDirection));

							auto lineLength = textPosition.get_line().length(segment_type::Character);
							textPosition.offset(segment_type::Character, min(linechar, lineLength));
						}
					}
					break;
				case TextUnit::Page:
					throw logic_error("Not yet implemented. Sorry!");
				case TextUnit::Document:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							textPosition = Begin();
							break;
						case ContentLinearDirection::Increasing:
							textPosition = End();
							break;
						case ContentLinearDirection::Auto:
							throw invalid_argument("Auto Linear Direction makes no sense for Caret movement.");
							break;
					}
					break;
			}
			break;
		case ContentAxis::X:
		case ContentAxis::Y:
			{
				const auto flow = GetTextDirectionAt(textPosition);
				MoveCaret(caret, direction.GetLogicalDirection(flow), unit);
				return;
			}
			break;
		case ContentAxis::LogicalTertiary:
		case ContentAxis::Z:
			throw invalid_argument("Can not move Text Caret along the Z axis.");
	}

	caret->MoveTo(textPosition);
}

void BasicTextFeature::HandleSceneChanged()
{
	if (auto sceneNode = GetSceneNode())
	{
		mInnerSceneNode = sceneNode->createChildSceneNode();
		mInnerSceneNode->attachObject(mOgreText.get());
		UpdateAlignmentExternalOnly();
		UpdateOverflow();
	}
	else
		mInnerSceneNode = nullptr;
}

void BasicTextFeature::HandleValueChanged(const optional<utf8> &oldValue, const optional<utf8> &newValue)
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
	auto theme = GetTheme();

	if (auto font = theme->GetFont())
	{
		if (auto fontMaterial = theme->GetFontMaterial())
		{
			mOgreText->SetFontAndMaterial(font, fontMaterial);
			UpdateOverflow();
		}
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
			SetPreferredSize(max(mOgreText->GetCharacterWidth(' ')/2, mOgreText->GetMaxWidth()), mOgreText->GetMaxHeight(), caretDepth);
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
