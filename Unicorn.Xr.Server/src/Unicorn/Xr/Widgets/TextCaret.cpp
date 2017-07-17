#include "TextCaret.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"
#include "Unicorn/Xr/Parts/Cube.hpp"
#include "Unicorn/Xr/Widgets/Features/TextFeature.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Viewers;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

TextCaret::TextCaret
(
	const shared_ptr<Viewer> &viewer,
	const shared_ptr<TextFeatureBase> &textFeature,
	const vec<double, 3> &spacePosition
) :
	Widget("Text Caret"),
	mViewer(viewer),
	mText(textFeature),
	mTextPosition(mText->GetCaretTextPosition(spacePosition)),
	mCube(AddChild(yield_shared(new Cube())))
{
	mText->AddCaret(static_pointer_cast<TextCaret>(shared_from_this()));
	OnTextPositionChanged();
}

TextCaret::TextCaret
(
	const shared_ptr<Viewer> &viewer,
	const shared_ptr<TextFeatureBase> &textFeature,
	any_text_iterator textPosition
) :
	Widget("Text Caret"),
	mViewer(viewer),
	mText(textFeature),
	mTextPosition(textPosition),
	mCube(AddChild(yield_shared(new Cube())))
{
	mText->AddCaret(static_pointer_cast<TextCaret>(shared_from_this()));
	OnTextPositionChanged();
}

bool TextCaret::GetGrabTargetable() const
{
	return true;
}

void TextCaret::RemoveSelf()
{
	mText->RemoveCaret(static_pointer_cast<TextCaret>(shared_from_this()));
}

shared_ptr<Viewer> TextCaret::GetViewer() const
{
	return mViewer;
}

any_text_iterator TextCaret::GetTextPosition() const
{
	return mTextPosition;
}

void TextCaret::MoveTo(const boost::qvm::vec<double, 3> &spacePosition)
{
	MoveTo(mText->GetCaretTextPosition(spacePosition));
}

void TextCaret::MoveTo(const Utils::Text::any_text_iterator &textPosition)
{
	mTextPosition = textPosition;
	OnTextPositionChanged();
}

void TextCaret::Move(ContentDirection direction, Unit unit)
{
	switch (direction.Axis)
	{
		case ContentAxis::LogicalPrimary:
			switch (unit)
			{
				case Unit::Character:
					Offset(segment_type::Character, char(direction.LinearDirection));
					break;
				case Unit::Page:
					throw logic_error("Not yet implemented. Sorry!");
					break;
				case Unit::Document:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							mTextPosition.align(segment_type::Line);
							OnTextPositionChanged();
							break;
						case ContentLinearDirection::Increasing:
							mTextPosition.align(segment_type::Line).offset
							(
								segment_type::Character,
								mTextPosition.get_line().length(segment_type::Character)
							);
							OnTextPositionChanged();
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
				case Unit::Character:
					{
						size_t linechar = mTextPosition.get_linechar_index();
						mTextPosition
							.align(segment_type::Line)
							.offset(segment_type::Line, char(direction.LinearDirection));

						auto lineLength = mTextPosition.get_line().length(segment_type::Character);
						mTextPosition.offset(segment_type::Character, min(linechar, lineLength));

						OnTextPositionChanged();
					}
					break;
				case Unit::Page:
					throw logic_error("Not yet implemented. Sorry!");
				case Unit::Document:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							mTextPosition = mText->Begin();
							OnTextPositionChanged();
							break;
						case ContentLinearDirection::Increasing:
							mTextPosition = mText->End();
							OnTextPositionChanged();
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
				const auto flow = mText->GetTextDirectionAt(mTextPosition);
				Move(direction.GetLogicalDirection(flow), unit);
			}
			break;
		case ContentAxis::LogicalTertiary:
		case ContentAxis::Z:
			throw invalid_argument("Can not move Text Caret along the Z axis.");
	}
}

void TextCaret::Offset(segment_type segmentType, ssize_t amount)
{
	mTextPosition.offset(segmentType, amount);
	OnTextPositionChanged();
}

void TextCaret::Align(segment_type segmentType)
{
	mTextPosition.align(segmentType);
	OnTextPositionChanged();
}

void TextCaret::Delete(ContentDirection direction, Unit unit)
{
	auto otherPosition = mTextPosition;

	switch (direction.Axis)
	{
		case ContentAxis::LogicalPrimary:
			switch (unit)
			{
				case Unit::Character:
					otherPosition.offset(segment_type::Character, char(direction.LinearDirection));
					break;
				case Unit::Page:
					throw logic_error("Not yet implemented. Sorry!");
					break;
				case Unit::Document:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							otherPosition.align(segment_type::Line);
							break;
						case ContentLinearDirection::Increasing:
							otherPosition.align(segment_type::Line).offset
							(
								segment_type::Character,
								mTextPosition.get_line().length(segment_type::Character)
							);
							break;
						case ContentLinearDirection::Auto:
							throw invalid_argument("Auto Linear Direction makes no sense for text deletion.");
							break;
					}
					break;
			}
			break;
		case ContentAxis::LogicalSecondary:
			throw logic_error("Caret-based line deletion not yet implemented. Sorry!");
		case ContentAxis::X:
		case ContentAxis::Y:
			{
				const auto flow = mText->GetTextDirectionAt(mTextPosition);
				Delete(direction.GetLogicalDirection(flow), unit);
			}
			break;
		case ContentAxis::LogicalTertiary:
		case ContentAxis::Z:
			throw invalid_argument("Can not move Text Caret or delete Text along the Z axis.");
	}

	mText->Delete(min(mTextPosition, otherPosition), max(mTextPosition, otherPosition));
}

void TextCaret::Insert(const any_text &text)
{
	mText->Insert(mTextPosition, text);
}

shared_ptr<TextSelection> TextCaret::GetAttachedSelection() const
{
	return mSelection;
}

void TextCaret::StartAttachedSelection()
{
	if (!mSelection)
	{
		const auto otherCaret = yield_shared(new TextCaret(mViewer, mText, mTextPosition));

		mSelection = yield_shared(new TextSelection(static_pointer_cast<TextCaret>(shared_from_this()), otherCaret));
		mText->AddSelection(mSelection);
	}
}

void TextCaret::StopAttachedSelection()
{
	if (mSelection)
	{
		// Remove Attached Caret
		const auto carets = mSelection->GetAttachedCarets();

		if (carets[0].get() != this)
			mText->RemoveCaret(carets[0]);
		else
			mText->RemoveCaret(carets[1]);

		mText->RemoveSelection(mSelection);
		mSelection = nullptr;
	}
}

void TextCaret::HandleThemeChanged()
{
	UpdateSize();
}

void TextCaret::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mCube->SetSize(newSize);
}

void TextCaret::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	if (grab->GetViewer() == mViewer)
	{
		if (mGrab)
		{
			if (!mSelection)
				StartAttachedSelection();
			else
				mSelection->GetOppositeCaret(static_pointer_cast<TextCaret>(shared_from_this()))->MoveTo(mTextPosition);

			mSelection->GetOppositeCaret(static_pointer_cast<TextCaret>(shared_from_this()))->AttachGrab(grab);
		}
		else
			AttachGrab(grab);
	}
}

void TextCaret::AttachGrab(const std::shared_ptr<Gestures::Grab> &grab)
{
	mTargetPosition = GetPosition();
	mGrab = make_shared<RelativeGrab>(grab, GetParent());

	mGrabUnmadeConnection =
		mGrab->GetAbsolute()->AddUnmadeHandler
		(
			[this]()
			{
				mGrabUnmadeConnection.disconnect();
				mGrabMoveConnection.disconnect();
				mGrab = nullptr;
			}
		);

	mGrabMoveConnection =
		mGrab->AddPoseChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				OnGrabMoved(o, n);
			}
		);
}

void TextCaret::OnTextPositionChanged()
{
	UpdateSelectedAll();
	SetPosition(mText->GetCaretSpacePosition(mTextPosition));
	UpdateSize();
	mTextPositionChanged(mTextPosition);
}

void TextCaret::UpdateSelectedAll()
{
	if (auto &&selection = mSelection)
	{
		size_t pos0 = selection->mCaret0->mTextPosition.get_codeunit_index();
		size_t pos1 = selection->mCaret1->mTextPosition.get_codeunit_index();
		size_t length = mText->End().get_codeunit_index();

		if (pos0 == 0 && pos1 == length)
			selection->mSelectedAll = true;
		else if (pos1 == 0 && pos0 == length)
			selection->mSelectedAll = true;
		else
			selection->mSelectedAll = false;
	}
}

void TextCaret::OnGrabMoved(const Pose &oldPose, const Pose &newPose)
{
	mTargetPosition += (newPose.Position - oldPose.Position);

	mTextPosition = mText->GetCaretTextPosition(mTargetPosition);
	OnTextPositionChanged();
}

void TextCaret::UpdateSize()
{
	const auto theme = GetTheme();

	if (mText->GetTextDirectionAt(mTextPosition).Orientation == ContentOrientation::Vertical)
		SetSize({mText->GetFontSize(mTextPosition), theme->GetCaretThickness(), theme->GetCaretDepth()});
	else
		SetSize({theme->GetCaretThickness(), mText->GetFontSize(mTextPosition), theme->GetCaretDepth()});
}
