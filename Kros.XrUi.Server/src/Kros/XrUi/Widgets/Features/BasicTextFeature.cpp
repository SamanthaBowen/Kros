#include "BasicTextFeature.hpp"

#include <algorithm>
#include <limits>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneNode.h>

#include "detail/SourceTextIterator.hpp"
#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Text2d;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Widgets::Features::detail;

BasicTextFeature::BasicTextFeature(const utf8 &name, shared_ptr<Source<utf8>> source, bool isMultiline) :
	TextFeature(name, move(source)),
	mIsMultiline(isMultiline),
	mTextBlock(AddChildUnowned(make_unique<TextBlock>())),
	//mOgreText(make_unique<MovableText>()),
	mAlignmentSource
	(
		Layout::Alignment
		(
			Layout::AlignmentMode::HorizontalLogical,
			{
				Layout::LinearAlignment::Center,
				Layout::LinearAlignment::Center,
				Layout::LinearAlignment::Center
			}
		)
	),
	mTextFlowSpecifiedSource(FlowSpec::UnspecifiedHorizontal),
	mOverflowModeSource(OverflowMode::ScaleEachLine)
{
	//InitializeOgre();

	//mOgreText->SetCharacterHeight(GetEffectiveStyle().Texts.FontSize / si::meters);

	//const auto textColor = GetEffectiveStyle().Colors.TextColor;
	//mOgreText->SetColour(Ogre::ColourValue(textColor.Red, textColor.Green, textColor.Blue, textColor.Alpha));

	// HACK: Line Spacing should be based on font size, not glyph bounding box.
	mTextBlock->SetLineSpacingRatio(1/1.2);
	//mOgreText->SetLineHeightRatio(1);
	//mOgreText->SetText(optional<utf32>(TryGetValue()).value_or(U"<unreadable source>"));

	mAlignmentSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateAlignmentAll();
		}
	);

	mTextFlowSpecifiedSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			OnSpecifiedTextFlowChanged(o.value(), n.value());
		}
	);

	mOverflowModeSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateOverflow();
		}
	);
	
	UpdateAlignmentAll();

	// TODO: Should this be here?
	UpdateSizeConstraints();
	UpdateOverflow();
}

/*
void BasicTextFeature::InitializeOgre()
{
	auto sceneNode = GetSceneNode();

	mOgreInner = sceneNode->createChildSceneNode();
	mOgreInner->attachObject(mOgreText.get());
}
*/

any_text_iterator BasicTextFeature::GetCaretTextPosition(vec<Length, 3> spacePosition)
{
	pair<size_t, size_t> lineAndLineChar = mTextBlock->GetCaretLineAndLineChar(XY(spacePosition));

	return
		SourceTextIterator<utf8>(GetWrapperSource())
			.offset(segment_type::Line, lineAndLineChar.first)
			.offset(segment_type::Character, lineAndLineChar.second);

	/*
	const auto ogreInner = GetOgreInnerSceneNode();

	Ogre::Vector3 spacePositionOgre(X(spacePosition) / si::meters, Y(spacePosition) / si::meters, Z(spacePosition) / si::meters);
	spacePositionOgre -= ogreInner->getPosition();
	spacePositionOgre /= ogreInner->getScale();

	pair<size_t, size_t> lineAndLineChar = mOgreText->GetCaretLineAndLineChar(spacePositionOgre);
	*/
}

vec<Length, 3> BasicTextFeature::GetCaretSpacePosition(const any_text_iterator &textPosition) const
{
	if (mIsMultiline)
		return XY0(mTextBlock->GetCaretPosition(textPosition.get_line_index(), textPosition.get_linechar_index()));
	else
		return XY0(mTextBlock->GetCaretPosition(0, textPosition.get_character_index()));

	/*
	const auto ogreInner = GetOgreInnerSceneNode();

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

	resultOgre *= ogreInner->getScale();
	resultOgre += ogreInner->getPosition();

	vec<Length, 3> result;

	X(result) = resultOgre.x * si::meters;
	Y(result) = resultOgre.y * si::meters;
	Z(result) = resultOgre.z * si::meters;

	return result;
	*/
}

any_text_iterator BasicTextFeature::GetOffsetTextPosition
(
	const any_text_iterator &textPosition,
	Layout::Direction direction, TextUnit unit
)
{
	auto offsetTextPosition = textPosition;

	switch (direction.Axis)
	{
		case Layout::Axis::LogicalPrimary:
			switch (unit)
			{
				case TextUnit::Character:
					offsetTextPosition.offset(segment_type::Character, char(direction.LinearDirection));
					break;
				case TextUnit::Page:
					throw logic_error("Internal Kros Error: Not yet implemented. Sorry!");
					break;
				case TextUnit::Document:
					switch (direction.LinearDirection)
					{
						case Layout::LinearDirection::Decreasing:
							offsetTextPosition.align(segment_type::Line);
							break;
						case Layout::LinearDirection::Increasing:
							offsetTextPosition.align(segment_type::Line).offset
							(
								segment_type::Character,
								offsetTextPosition.get_line().length(segment_type::Character)
							);
							break;
						case Layout::LinearDirection::Auto:
							throw invalid_argument("Auto Linear Direction makes no sense for text position offsets.");
							break;
					}
					break;
			}
			break;
		case Layout::Axis::LogicalSecondary:
			switch (unit)
			{
				case TextUnit::Character:
					{
						auto lineIndex = offsetTextPosition.get_line_index();

						if (lineIndex == 0 && direction.LinearDirection == Layout::LinearDirection::Decreasing)
							offsetTextPosition = GetBeginTextPosition();
						else
						{
							auto linechar = offsetTextPosition.get_linechar_index();
							offsetTextPosition
								.align(segment_type::Line)
								.offset(segment_type::Line, char(direction.LinearDirection));

							auto lineLength = offsetTextPosition.get_line().length(segment_type::Character);
							offsetTextPosition.offset(segment_type::Character, min(linechar, lineLength));
						}
					}
					break;
				case TextUnit::Page:
					throw logic_error("Not yet implemented. Sorry!");
				case TextUnit::Document:
					switch (direction.LinearDirection)
					{
						case Layout::LinearDirection::Decreasing:
							offsetTextPosition = GetBeginTextPosition();
							break;
						case Layout::LinearDirection::Increasing:
							offsetTextPosition = GetEndTextPosition();
							break;
						case Layout::LinearDirection::Auto:
							throw invalid_argument("Auto Linear Direction makes no sense for Caret movement.");
							break;
					}
					break;
			}
			break;
		case Layout::Axis::X:
		case Layout::Axis::Y:
			{
				const auto flow = GetTextDirectionAt(offsetTextPosition);
				return GetOffsetTextPosition(textPosition, direction.GetLogicalDirection(flow), unit);
			}
			break;
		case Layout::Axis::LogicalTertiary:
		case Layout::Axis::Z:
			throw invalid_argument("Can not offset text position along the Z axis.");
	}

	return offsetTextPosition;
}

Length BasicTextFeature::GetFontSize(const any_text_iterator &textPosition) const
{
	const auto &textStyle = GetEffectiveStyle().Texts;

	/*
		TODO: This shouldn't be scaled based on visual scale?
		TextCaret needs to know the visual font size, so maybe rename this function to GetVisualFontSize?
	*/


	// HACK: TextBlock should offer a GetCaretSizeAtPosition instead.
	return mTextBlock->GetSecondaryScale() * textStyle.FontSize;
	//return textStyle.FontSize * Y(GetSize())/Y(GetPreferredSize());
}

Layout::Flow BasicTextFeature::GetTextDirectionAt(const any_text_iterator &textPosition) const
{
	return Layout::Flow::LtrTtb;
}

Layout::Alignment BasicTextFeature::GetAlignment() const
{
	return mAlignmentSource.GetValue();
}

void BasicTextFeature::SetAlignment(const Layout::Alignment &alignment)
{
	mAlignmentSource.SetValue(alignment);
}

FlowSpec BasicTextFeature::GetSpecifiedTextFlow() const
{
	return mTextFlowSpecifiedSource.GetValue();
}

void BasicTextFeature::SetSpecifiedTextFlow(const FlowSpec &textFlow)
{
	mTextFlowSpecifiedSource.SetValue(textFlow);
}

Flow BasicTextFeature::GetEffectiveTextFlow() const
{
	return GetSpecifiedTextFlow().Compute(GetEffectiveStyle().Flows);
}

BasicTextFeature::OverflowMode BasicTextFeature::GetOverflowMode() const
{
	return mOverflowModeSource.GetValue();
}

void BasicTextFeature::SetOverflowMode(OverflowMode overflowMode)
{
	mOverflowModeSource.SetValue(overflowMode);
}

void BasicTextFeature::HandleValueChanged(const optional<utf8> &oldValue, const optional<utf8> &newValue)
{
	TextFeature::HandleValueChanged(oldValue, newValue);

	UpdateContents(newValue);
}

void BasicTextFeature::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
	{
		mTextBlock->SetSize(XY(newSize));
		//UpdateAlignmentExternalOnly();
		UpdateOverflow();
	}
}

void BasicTextFeature::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateContents(TryGetValue());

	/*
	const auto textColor = newStyle.Colors.TextColor;
	mOgreText->SetColour(Ogre::ColourValue(textColor.Red, textColor.Green, textColor.Blue, textColor.Alpha));
	
	const auto specifiedTextFlow = GetSpecifiedTextFlow();
	OnEffectiveTextFlowChanged(specifiedTextFlow.Compute(oldStyle.Flows), specifiedTextFlow.Compute(newStyle.Flows));
	
	const auto &textStyle = newStyle.Texts;
	mOgreText->SetCharacterHeight(textStyle.FontSize / si::meters);
	UpdateSizeConstraints();
	UpdateOverflow();
	*/
}

void BasicTextFeature::HandleThemeChanged()
{
	UpdateContents(TryGetValue());

	/*
	auto theme = GetTheme();

	if (auto font = theme->GetFont())
	{
		if (auto fontMaterial = theme->GetFontMaterial())
		{
			mOgreText->SetFontAndMaterial(font, fontMaterial);
			UpdateSizeConstraints();
			UpdateOverflow();
		}
	}
	*/
}

void BasicTextFeature::UpdateContents(const optional<utf8>& contents)
{
	const auto& effectiveStyle = GetEffectiveStyle();
	const auto font = Font(GetTheme()->GetFontFace(), effectiveStyle.Texts.FontSize);
	const auto color = effectiveStyle.Colors.TextColor;

	utf8_view contentsEffective;

	if (contents)
		contentsEffective = *contents;
	else
		contentsEffective = "<unreadable source>";

	mTextBlock->Clear();

	if (mIsMultiline)
	{
		const auto lineCount = contentsEffective.end().get_line_index() + 1;
		auto lineBegin = contentsEffective.begin();

		for (size_t l = 0; l < lineCount; ++l)
		{
			auto lineEnd = lineBegin;
			lineEnd.offset(segment_type::Line, 1);

			mTextBlock->AddLine(font);
			mTextBlock->AddRun(font, color, contentsEffective, lineBegin, lineEnd);

			lineBegin = lineEnd;
		}
	}
	else
		mTextBlock->AddRun(font, color, contentsEffective);

	mTextBlock->FinishAdding();
	UpdateSizeConstraints();

	/*
	mOgreText->SetText(newValue ? utf32(*newValue) : U"<unreadable source>");
	UpdateSizeConstraints();
	UpdateOverflow();
	*/
}

void BasicTextFeature::UpdateAlignmentAll()
{
	const auto alignment = mAlignmentSource.GetValue().GetXYZ(GetEffectiveTextFlow());
	mTextBlock->SetLineAlignment(XY(alignment));
	mTextBlock->SetPosition(0, 0, Z(alignment) * Z(GetSize()) / 2);

	/*
	const auto ogreInner = GetOgreInnerSceneNode();

	const auto v = mAlignmentSource.GetValue().GetXYZ(GetEffectiveTextFlow());

	mOgreText->SetAlignment(Ogre::Vector2(X(v), Y(v)));

	const vec<double, 3> innerPosition =
		{
			X(GetSize())/2 * X(v) / si::meters,
			Y(GetSize())/2 * Y(v) / si::meters,
			Z(GetSize())/2 * Z(v) / si::meters
		};

	ogreInner->setPosition(X(innerPosition), Y(innerPosition), Z(innerPosition));
	*/
}

/*
void BasicTextFeature::UpdateAlignmentExternalOnly()
{
	const auto v = mAlignmentSource.GetValue().GetXYZ(GetEffectiveTextFlow());

	const vec<double, 3> innerPosition =
		{
			X(GetSize())/2 * X(v) / si::meters,
			Y(GetSize())/2 * Y(v) / si::meters,
			Z(GetSize())/2 * Z(v) / si::meters
		};

	GetOgreInnerSceneNode()->setPosition(X(innerPosition), Y(innerPosition), Z(innerPosition));
}
*/

vec<Length, 3> BasicTextFeature::CalculatePreferredSize() const
{
	const auto preferredSize2d = mTextBlock->GetPreferredSize();
	return { X(preferredSize2d), Y(preferredSize2d), GetTheme()->GetCaretDepth() };

	/*
	const auto textStyle = GetEffectiveStyle().Texts;

	// TODO: Custom Line Height Ratio
	const auto characterHeight = textStyle.FontSize;
	const auto preferredHeight = characterHeight + (mOgreText->GetLineCount() - 1)*(characterHeight * 1.0);

	return
		{
			// TODO: GlyphFont aware to do X(mFont->GetGlyphByCodepoint(U' ').Size)
			// TODO: max(mOgreText->GetCharacterWidth(' ')/2, mOgreText->GetMaxWidth()) * si::meters,
			max<Length>
			(
				textStyle.FontSize/2,
				mOgreText->GetMaxWidth() * si::meters
			),
			preferredHeight,
			GetTheme()->GetCaretDepth()
		};
	*/
}

void BasicTextFeature::UpdateOverflow()
{
	if (mOverflowModeSource.GetValue() == OverflowMode::ScaleEachLine)
	{
		/*
		const auto ogreInner = GetOgreInnerSceneNode();

		auto size = GetSize();
		const auto preferredSize = CalculatePreferredSize();

		ogreInner->setScale
		(
			min<double>(1.0, X(size)/X(preferredSize)),
			min<double>(1.0, Y(size)/Y(preferredSize)),
			1
		);
		*/

		UpdateCarets();
	}
}

void BasicTextFeature::UpdateSizeConstraints()
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());
	const auto caretDepth = GetTheme()->GetCaretDepth();

	SizeConstraints sizeConstraints;

	sizeConstraints.Minimum = { zeroLength, zeroLength, caretDepth };
	sizeConstraints.Preferred = CalculatePreferredSize();
	sizeConstraints.Maximum = { infLength, infLength, caretDepth };

	SetSizeConstraints(sizeConstraints);
}

/*
locked_ptr<Ogre::SceneNode> BasicTextFeature::GetOgreInnerSceneNode() const
{
	return locked_ptr(GetSceneNode(), mOgreInner);
}
*/

void BasicTextFeature::OnSpecifiedTextFlowChanged(const FlowSpec &oldTextFlow, const FlowSpec &newTextFlow)
{
	const auto &flows = GetEffectiveStyle().Flows;
	
	OnEffectiveTextFlowChanged(oldTextFlow.Compute(flows), newTextFlow.Compute(flows));
}

void BasicTextFeature::OnEffectiveTextFlowChanged(const Flow &oldTextFlow, const Flow &newTextFlow)
{
	// TODO: Set Direction in MovableText.
	UpdateAlignmentAll();
	
	HandleEffectiveTextFlowChanged(oldTextFlow, newTextFlow);
}
