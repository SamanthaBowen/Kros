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

#include "BasicTextFeature.hpp"

#include <algorithm>
#include <limits>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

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
	// HACK: Line Spacing should be based on font size, not glyph bounding box.
	mTextBlock->SetLineSpacingRatio(1/1.2);

	mAlignmentSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateLineAlignment();
			UpdateZAlignment();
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
	
	UpdateLineAlignment();
	UpdateZAlignment();

	// TODO: Should this be here?
	UpdateSizeConstraints();
	UpdateOverflow();
}

any_text_iterator BasicTextFeature::GetCaretTextPosition(vec<Length, 3> spacePosition)
{
	pair<size_t, size_t> lineAndLineChar = mTextBlock->GetCaretLineAndLineChar(XY(spacePosition));

	return
		SourceTextIterator<utf8>(GetWrapperSource())
			.offset(segment_type::Line, lineAndLineChar.first)
			.offset(segment_type::Character, lineAndLineChar.second);
}

vec<Length, 3> BasicTextFeature::GetCaretSpacePosition(const any_text_iterator &textPosition) const
{
	if (mIsMultiline)
		return XY0(mTextBlock->GetCaretPosition(textPosition.get_line_index(), textPosition.get_linechar_index()));
	else
		return XY0(mTextBlock->GetCaretPosition(0, textPosition.get_character_index()));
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
					offsetTextPosition.offset(segment_type::Character, int8_t(direction.LinearDirection));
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
								.offset(segment_type::Line, int8_t(direction.LinearDirection));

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
		UpdateZAlignment();
		UpdateOverflow();
	}
}

void BasicTextFeature::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateContents(TryGetValue());
}

void BasicTextFeature::HandleThemeChanged()
{
	UpdateContents(TryGetValue());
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
}

void BasicTextFeature::UpdateLineAlignment()
{
	const auto alignment = mAlignmentSource.GetValue().GetXYZ(GetEffectiveTextFlow());
	mTextBlock->SetLineAlignment(XY(alignment));
	
}

void BasicTextFeature::UpdateZAlignment()
{
	const auto alignment = mAlignmentSource.GetValue().GetXYZ(GetEffectiveTextFlow());
	mTextBlock->SetPosition(0, 0, Z(alignment) * Z(GetSize()) / 2);
}

vec<Length, 3> BasicTextFeature::CalculatePreferredSize() const
{
	const auto preferredSize2d = mTextBlock->GetPreferredSize();
	return { X(preferredSize2d), Y(preferredSize2d), GetTheme()->GetCaretDepth() };
}

void BasicTextFeature::UpdateOverflow()
{
	if (mOverflowModeSource.GetValue() == OverflowMode::ScaleEachLine)
		UpdateCarets();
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

void BasicTextFeature::OnSpecifiedTextFlowChanged(const FlowSpec &oldTextFlow, const FlowSpec &newTextFlow)
{
	const auto &flows = GetEffectiveStyle().Flows;
	
	OnEffectiveTextFlowChanged(oldTextFlow.Compute(flows), newTextFlow.Compute(flows));
}

void BasicTextFeature::OnEffectiveTextFlowChanged(const Flow &oldTextFlow, const Flow &newTextFlow)
{
	// TODO: Set Direction in TextBlock.
	UpdateLineAlignment();

	HandleEffectiveTextFlowChanged(oldTextFlow, newTextFlow);
}
