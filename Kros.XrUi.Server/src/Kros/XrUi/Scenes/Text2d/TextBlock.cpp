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

#include "TextBlock.hpp"

#include "FontTextRun.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Text2d;

namespace
{
	constexpr quantity<si::length> ZeroLength = quantity<si::length>::from_value(0);
}

class TextBlock::Line
{
	public:
		quantity<si::length> PrimaryScale;

		Line(Line&& other) = default;
		Line(Font initialFont);

		BoxEdges2d<double> GetAlignmentBox() const;
		double GetBaselineLength() const;
		double GetPrimaryStartThickness() const;

		const vector<unique_ptr<FontTextRun>>& GetRuns() const;
		void AddRun(unique_ptr<FontTextRun> run);

		vec<double, 2> GetCaretPosition(size_t lineChar) const;
		size_t GetCaretLineChar(vec<double, 2> position) const;
		size_t GetLastLineChar() const;
	private:
		Font mInitialFont;
		vector<unique_ptr<FontTextRun>> mRuns;
};

TextBlock::Line::Line(Font initialFont) :
	PrimaryScale(1 * si::meters),
	mInitialFont(move(initialFont))
{
}

BoxEdges2d<double> TextBlock::Line::GetAlignmentBox() const
{
	if (mRuns.size())
	{
		BoxEdges2d<double> result = { 0, 0, 0, 0 };
		double p = 0;

		for (const auto& run : mRuns)
		{
			const auto runBaselineLength = run->GetBaselineLength();
			const auto runThickness = run->GetThickness();

			// TODO: Allow vertical text layout.
			result.Left = min(result.Left, p + runThickness.Left);
			result.Right = max(result.Right, p + runBaselineLength + runThickness.Right);
			result.Bottom = min(result.Bottom, runThickness.Bottom);
			result.Top = max(result.Top, runThickness.Top);

			p += runBaselineLength;
		}

		return result;
	}
	else
	{
		const auto initialMaxBox = mInitialFont.GetMaxBoundingBox();

		// TODO: Allow vertical text layout.
		return BoxEdges2d<double> { 0, 0, initialMaxBox.Bottom / si::meters, initialMaxBox.Top / si::meters };
	}
}

double TextBlock::Line::GetBaselineLength() const
{
	double result = 0;

	for (const auto& run : mRuns)
		result += run->GetBaselineLength();
	
	return result;
}

const vector<unique_ptr<FontTextRun>>& TextBlock::Line::GetRuns() const
{
	return mRuns;
}

void TextBlock::Line::AddRun(unique_ptr<FontTextRun> run)
{
	return mRuns.push_back(move(run));
	mInitialFont = Font();
}

vec<double, 2> TextBlock::Line::GetCaretPosition(size_t lineChar) const
{
	// TODO: Allow other writing directions.

	size_t runChar = lineChar;
	double p = 0;

	for (size_t runIndex = 0; runIndex < mRuns.size(); ++runIndex)
	{
		const auto& run = mRuns[runIndex];
		const auto runCharCount = run->GetCaretRunCharCount();

		if (runChar <= runCharCount)
			return vec<double, 2> { p, 0 } + run->GetCaretPosition(runChar);
		else if (runIndex == mRuns.size() - 1)
			return vec<double, 2> { p, 0 } + run->GetCaretPosition(run->GetCaretRunCharCount());
		else
		{
			runChar -= runCharCount;
			p += run->GetBaselineLength();
		}
	}

	// This should only happen if the line is completely empty.
	const auto initialMaxBox = mInitialFont.GetMaxBoundingBox();

	// TODO: Allow vertical text layout.
	return vec<double, 2> { 0, ( (initialMaxBox.Top + initialMaxBox.Bottom) / 2 ) / si::meters };
}

size_t TextBlock::Line::GetCaretLineChar(vec<double, 2> position) const
{
	// TODO: Allow other writing directions.

	size_t lineChar = 0;
	double p = X(position);

	for (size_t runIndex = 0; runIndex < mRuns.size(); ++runIndex)
	{
		const auto& run = mRuns[runIndex];

		if ((p < 0) or (runIndex == mRuns.size() - 1))
			return lineChar + run->GetCaretRunCharIndex({ p, 0 });

		lineChar += run->GetCaretRunCharCount();
		p -= run->GetBaselineLength();
	}

	// This should only happen if there are no runs.
	return 0;
}

size_t TextBlock::Line::GetLastLineChar() const
{
	size_t lineChar = 0;

	for (const auto& run : mRuns)
		lineChar += run->GetCaretRunCharCount();

	return lineChar;
}

TextBlock::TextBlock() :
	mSize({ ZeroLength, ZeroLength }),
	mSizePreferred({ 0, 0 }),
	mLineSpacingRatio(1),
	mLineAlignment({ -1.0, 1.0 }),
	mSecondaryScale(1 * si::meters)
{
}

TextBlock::~TextBlock()
{
}

vec<TextBlock::Length, 2> TextBlock::GetSize() const
{
	return mSize;
}

void TextBlock::SetSize(vec<Length, 2> size)
{
	mSize = size;
	UpdateLayout();
}

vec<TextBlock::Length, 2> TextBlock::GetPreferredSize() const
{
	return mSizePreferred * si::meters;
}

double TextBlock::GetLineSpacingRatio() const
{
	return mLineSpacingRatio;
}

void TextBlock::SetLineSpacingRatio(double lineSpacingRatio)
{
	mLineSpacingRatio = lineSpacingRatio;
	UpdatePreferredLayout();
}

vec<double, 2> TextBlock::GetLineAlignment() const
{
	return mLineAlignment;
}

void TextBlock::SetLineAlignment(vec<double, 2> lineAlignment)
{
	mLineAlignment = lineAlignment;
	UpdateLayout();
}

void TextBlock::Clear()
{
	mLines.clear();
}

void TextBlock::AddRun
(
	Font font, Colora color,
	utf8_view body,
	utf8_view::text_iterator begin,
	utf8_view::text_iterator end
)
{
	if (mLines.size() <= 0)
		mLines.emplace_back(font);

	auto run = AddChildUnowned(make_unique<FontTextRun>(move(font), color));
	run->SetText(body, begin, end);

	mLines.at(mLines.size() - 1).AddRun(move(run));
}

void TextBlock::AddLine(Font initialFont)
{
	mLines.emplace_back(move(initialFont));
}

void TextBlock::FinishAdding()
{
	UpdatePreferredLayout();
}

void TextBlock::UpdatePreferredLayout()
{
	mSizePreferred = { 0, 0 };

	for (const auto& line : mLines)
	{
		const auto lineAlignmentBox = line.GetAlignmentBox();

		// TODO: Allow vertical text layout.
		X(mSizePreferred) = max(X(mSizePreferred), lineAlignmentBox.Right - lineAlignmentBox.Left);
		Y(mSizePreferred) += mLineSpacingRatio * (lineAlignmentBox.Top - lineAlignmentBox.Bottom);
	}

	UpdateLayout();
}

void TextBlock::UpdateLayout()
{
	// TODO: Allow vertical text layout.
	// Check for zero so we avoid 0/0 indeterminate form.
	if (Y(mSizePreferred) != 0)
		mSecondaryScale = min(Y(mSize) / Y(mSizePreferred), 1.0 * si::meters);
	else
		mSecondaryScale = 1.0 * si::meters;

	const auto secondarySize = mSecondaryScale * Y(mSizePreferred);
	quantity<si::length> s = (secondarySize + Y(mLineAlignment)*(Y(mSize) - secondarySize)) / 2;

	for (auto& line : mLines)
	{
		const auto lineAlignmentBox = line.GetAlignmentBox();

		// TODO: Allow other layouts besides LTR->TTB.
		s -= mSecondaryScale * lineAlignmentBox.Top;

		// TODO: Allow vertical text layout.
		const auto linePrimarySizePreferred = lineAlignmentBox.Right - lineAlignmentBox.Left;

		// Check for zero so we avoid 0/0 indeterminate form.
		if (linePrimarySizePreferred != 0)
			line.PrimaryScale = min(X(mSize)/linePrimarySizePreferred, 1.0 * si::meters);
		else
			line.PrimaryScale = 1.0 * si::meters;

		const auto linePrimarySize = line.PrimaryScale * linePrimarySizePreferred;
		quantity<si::length> p = (-linePrimarySize + X(mLineAlignment)*(X(mSize) - linePrimarySize)) / 2;
		p += line.PrimaryScale * lineAlignmentBox.Left;

		for (const auto& run : line.GetRuns())
		{
			// TODO: Allow vertical text layout.
			run->SetPosition({ p, s });
			run->SetScale({ line.PrimaryScale, mSecondaryScale });

			p += line.PrimaryScale * run->GetBaselineLength();
		}

		// TODO: Allow other layouts besides LTR->TTB.
		s += mSecondaryScale * lineAlignmentBox.Bottom;
		s -= mSecondaryScale * (mLineSpacingRatio - 1) * (lineAlignmentBox.Top - lineAlignmentBox.Bottom);
	}
}

vec<TextBlock::Length, 2> TextBlock::GetCaretPosition(size_t line, size_t lineChar) const
{
	// TODO: Allow vertical text layout.
	const auto secondarySize = mSecondaryScale * Y(mSizePreferred);
	quantity<si::length> s = (secondarySize + Y(mLineAlignment)*(Y(mSize) - secondarySize)) / 2;

	for (size_t i = 0; i < line; ++i)
	{
		const auto lineAlignmentBox = mLines.at(i).GetAlignmentBox();

		// TODO: Allow other layouts besides LTR->TTB.
		s -= mSecondaryScale * lineAlignmentBox.Top;
		s += mSecondaryScale * lineAlignmentBox.Bottom;
		s -= mSecondaryScale * (mLineSpacingRatio - 1) * (lineAlignmentBox.Top - lineAlignmentBox.Bottom);
	}

	{
		// HACK: If beyond last line, select last character index.
		if (mLines.size() <= line)
		{
			line = mLines.size() - 1;
			lineChar = mLines.at(line).GetLastLineChar();
		}

		const auto& l = mLines.at(line);
		const auto lineAlignmentBox = l.GetAlignmentBox();

		// TODO: Allow other layouts besides LTR->TTB.
		s -= mSecondaryScale * lineAlignmentBox.Top;
		const auto linePrimarySizePreferred = lineAlignmentBox.Right - lineAlignmentBox.Left;
		const auto linePrimarySize = l.PrimaryScale * linePrimarySizePreferred;
		quantity<si::length> p = (-linePrimarySize + X(mLineAlignment)*(X(mSize) - linePrimarySize)) / 2;
		p += l.PrimaryScale * lineAlignmentBox.Left;

		const auto relative = l.GetCaretPosition(lineChar);

		// TODO: Allow other layouts besides LTR->TTB.
		return { p + l.PrimaryScale * X(relative), s + mSecondaryScale * Y(relative) };
	}
}

pair<size_t, size_t> TextBlock::GetCaretLineAndLineChar(vec<Length, 2> position) const
{
	// TODO: Allow other layouts besides LTR->TTB.
	const auto secondarySize = mSecondaryScale * Y(mSizePreferred);
	quantity<si::length> s = (secondarySize + Y(mLineAlignment)*(Y(mSize) - secondarySize)) / 2;

	if (Y(position) > s)
		return { 0, 0 };

	for (size_t lineIndex = 0; lineIndex < mLines.size(); ++lineIndex)
	{
		const auto& line = mLines.at(lineIndex);
		const auto lineAlignmentBox = line.GetAlignmentBox();

		// TODO: Allow other layouts besides LTR->TTB.
		s -= mSecondaryScale * lineAlignmentBox.Top;

		if (Y(position) > s + mSecondaryScale * lineAlignmentBox.Bottom)
		{
			const auto linePrimarySizePreferred = lineAlignmentBox.Right - lineAlignmentBox.Left;
			const auto linePrimarySize = line.PrimaryScale * linePrimarySizePreferred;
			quantity<si::length> p = (-linePrimarySize + X(mLineAlignment)*(X(mSize) - linePrimarySize)) / 2;
			p += line.PrimaryScale * lineAlignmentBox.Left;

			// TODO: Allow other layouts besides LTR->TTB.
			vec<double, 2> relative;
			X(relative) = (X(position) - p) / line.PrimaryScale;
			Y(relative) = (Y(position) - s) / mSecondaryScale;
			return { lineIndex, mLines.at(lineIndex).GetCaretLineChar(relative) };
		}

		// TODO: Allow other layouts besides LTR->TTB.
		s += mSecondaryScale * lineAlignmentBox.Bottom;
		s -= mSecondaryScale * (mLineSpacingRatio - 1) * (lineAlignmentBox.Top - lineAlignmentBox.Bottom);
	}

	if (mLines.size() <= 0)
		return { 0, 0 };
	else
		return { mLines.size() - 1, mLines.at(mLines.size() - 1).GetLastLineChar() };
}

double TextBlock::GetSecondaryScale() const
{
	return mSecondaryScale / si::meters;
}
