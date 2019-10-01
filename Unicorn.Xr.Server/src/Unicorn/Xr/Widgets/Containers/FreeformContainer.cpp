#include "FreeformContainer.hpp"

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Sources/ThemeDefaultSource.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

shared_ptr<Source<Layout::BoxThicknessSpec>> FreeformContainer::CreateDefaultDefaultFramePaddingSource()
{
	return make_shared<ThemeDefaultSource<Layout::BoxThicknessSpec>>(this, &Theme::GetFreeformContainerFramePadding);
}

FreeformContainer::FreeformContainer() :
	FreeformContainer("Freeform Container")
{
}

FreeformContainer::FreeformContainer(utf8 name) :
	Container(move(name)),
	mArrangeableDimensions({ true, true, true })
{
	mDefaultFramePaddingSource->SetInnerSource(CreateDefaultDefaultFramePaddingSource());
}

FreeformContainer::~FreeformContainer()
{
}

void FreeformContainer::AddWidgetImpl(Widget *widget, bool keepBox)
{
	constexpr auto zeroLen = Length::from_value(0);

	if (!keepBox)
	{
		auto current = GetWidgets();

		auto minX = zeroLen, maxX = zeroLen;
		auto minY = zeroLen, maxY = zeroLen;
		auto minZ = zeroLen, maxZ = zeroLen;

		// Accumulate max dimensions occupied.
		for (auto &&someWidget : current)
		{
			auto &&somePosition = someWidget->GetPose().Position;
			auto &&someSizeHalf = GetArrangementSize(someWidget)/2;

			minX = min(minX, X(somePosition) - X(someSizeHalf));
			maxX = max(maxX, X(somePosition) + X(someSizeHalf));

			minY = min(minY, Y(somePosition) - Y(someSizeHalf));
			maxY = max(maxY, Y(somePosition) + Y(someSizeHalf));

			minZ = min(minZ, Z(somePosition) - Z(someSizeHalf));
			maxZ = max(maxZ, Z(somePosition) + Z(someSizeHalf));
		}

		const bool widgetIsAutoSized = widget->GetIsAutoSized();

		// Non-Auto Sized widgets forced to Manual Size Mode.
		if (widget->GetIsAutoSized())
			mWidgetInfos.emplace(widget, WidgetInfo(SizeMode::Preferred));
		else
			mWidgetInfos.emplace(widget, WidgetInfo(SizeMode::Manual));

		AddWidgetInternal(widget);

		UpdateWidgetRules(widget);

		const auto midX = (minX + maxX)/2;
		const auto midY = (minY + maxY)/2;
		const auto midZ = (minZ + maxZ)/2;

		const auto deltaX = maxX - minX;
		const auto deltaY = maxY - minY;
		const auto deltaZ = maxZ - minZ;

		Pose suggestedPose;
		const auto suggestedSize =
			GetArrangementSize(widget, widgetIsAutoSized ? widget->GetPreferredSize() : widget->GetSize());

		if (deltaX <= deltaY && deltaX <= deltaZ)
		{
			const auto cellWidthDiv2 = X(suggestedSize)/2;

			if (midX < 0*m)
				suggestedPose = Pose(maxX + cellWidthDiv2, midY, midZ);
			else
				suggestedPose = Pose(minX - cellWidthDiv2, midY, midZ);
		}
		else if (deltaY <= deltaX && deltaY <= deltaZ)
		{
			const auto cellHeightDiv2 = Y(suggestedSize)/2;

			if (midY < 0*m)
				suggestedPose = Pose(midX, maxY + cellHeightDiv2, midZ);
			else
				suggestedPose = Pose(midX, minY - cellHeightDiv2, midZ);
		}
		else
		{
			const auto cellDepthDiv2 = Z(suggestedSize)/2;

			if (midZ < 0*m)
				suggestedPose = Pose(midX, midY, maxZ + cellDepthDiv2);
			else
				suggestedPose = Pose(midX, midY, minZ - cellDepthDiv2);
		}

		auto box = Box(suggestedPose, suggestedSize);
		ConstrictDimensions(box);
		SetArrangementBox(widget, box);
	}
	else
	{
		mWidgetInfos.emplace(widget, WidgetInfo(SizeMode::Manual));
		AddWidgetInternal(widget);
		UpdateWidgetRules(widget);
	}

	UpdateSizeConstraints();
}

void FreeformContainer::AddWidgetImpl(Widget *widget, SizeMode sizeMode)
{
	// TODO: Exception if Size Mode is not manual but widget is not Auto Sized.

	switch (sizeMode)
	{
		case SizeMode::Preferred:
			AddWidgetImpl(widget, false);
			return;
		case SizeMode::Manual:
			AddWidgetImpl(widget, true);
			return;
	}
}

void FreeformContainer::AddWidgetImpl(Widget *widget, const Box &box)
{
	mWidgetInfos.emplace(widget, WidgetInfo(SizeMode::Manual));
	AddWidgetInternal(widget);

	Box box2 = box;
	ConstrictDimensions(box2);
	SetArrangementBox(widget, box2);
	UpdateSizeConstraints();
}

void FreeformContainer::RemoveWidget(Widget *widget)
{
	mWidgetInfos.erase(widget);
	RemoveWidgetInternal(widget);
	UpdateSizeConstraints();
}

FreeformContainer::SizeMode FreeformContainer::GetWidgetSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).SizeMode;
}

namespace
{
	bool is_defined(typename FreeformContainer::SizeMode obj)
	{
		switch (obj)
		{
			case FreeformContainer::SizeMode::Manual:
			case FreeformContainer::SizeMode::Preferred:
				return true;
		}

		return false;
	}
}

void FreeformContainer::SetWidgetSizeMode(Widget *widget, SizeMode sizeMode)
{
	if (sizeMode != SizeMode::Manual && widget->GetIsAutoSized())
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (!is_defined(sizeMode))
		throw invalid_argument("Invalid enum value.");

	mWidgetInfos.at(widget).SizeMode = sizeMode;
	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
}

void FreeformContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	for (auto &&widgetInfoPair : mWidgetInfos)
		ConstrainWidget(widgetInfoPair.first);
}

void FreeformContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	if (!GetCompartment(widget)->GetGrabbed())
	{
		ConstrainWidget(widget);
		UpdateSizeConstraints();
	}
}

void FreeformContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangementSizeConstraints)
{
	UpdateWidgetSize(widget);
}

void FreeformContainer::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(widget, SizeMode::Manual);
}

void FreeformContainer::HandleWidgetReleased(Widget *widget)
{
	ConstrainWidget(widget);
	UpdateSizeConstraints();
}

void FreeformContainer::ConstrainWidget(Widget *widget)
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	const auto containerSize = GetSize();
	const auto containerHalfSize = containerSize/2;

	const auto minX = -X(containerHalfSize);
	const auto maxX = X(containerHalfSize);
	const auto minY = -Y(containerHalfSize);
	const auto maxY = Y(containerHalfSize);
	const auto minZ = -Z(containerHalfSize);
	const auto maxZ = Z(containerHalfSize);

	const auto &containerBox = Box(Pose(), containerSize);

	auto box = GetArrangementBox(widget);
	ConstrictDimensions(box);

	bool arrange = false;
	auto minXOff = infLength;
	auto minYOff = infLength;
	auto minZOff = infLength;
	auto maxXOff = -infLength;
	auto maxYOff = -infLength;
	auto maxZOff = -infLength;

	for (auto &&corner : box.GetCorners())
	{
		minXOff = min(X(corner) - minX, minXOff);
		minYOff = min(Y(corner) - minY, minYOff);
		minZOff = min(Z(corner) - minZ, minZOff);
		maxXOff = max(X(corner) - maxX, maxXOff);
		maxYOff = max(Y(corner) - maxY, maxYOff);
		maxZOff = max(Z(corner) - maxZ, maxZOff);

		if (!containerBox.Contains(corner))
			arrange = true;
	}

	if (arrange)
	{
		// If it's too big to fit anyway, let's just center.

		if (-minXOff + maxXOff > zeroLength)
			X(box.Pose.Position) = minXOff = maxXOff = zeroLength;
		else
		{
			minXOff = min(minXOff, zeroLength);
			maxXOff = max(maxXOff, zeroLength);
		}

		if (-minYOff + maxYOff > zeroLength)
			Y(box.Pose.Position) = minYOff = maxYOff = zeroLength;
		else
		{
			minYOff = min(minYOff, zeroLength);
			maxYOff = max(maxYOff, zeroLength);
		}

		if (-minZOff + maxZOff > zeroLength)
			Z(box.Pose.Position) = minZOff = maxZOff = zeroLength;
		{
			minZOff = min(minZOff, zeroLength);
			maxZOff = max(maxZOff, zeroLength);
		}

		X(box.Pose.Position) = clamp(X(box.Pose.Position) - minXOff - maxXOff, minX, maxX);
		Y(box.Pose.Position) = clamp(Y(box.Pose.Position) - minYOff - maxYOff, minY, maxY);
		Z(box.Pose.Position) = clamp(Z(box.Pose.Position) - minZOff - maxZOff, minZ, maxZ);

		SetArrangementPose(widget, box.Pose);
	}
}

void FreeformContainer::ConstrictDimensions(Geometry::Box &box) const
{
	const auto size = GetSize();

	if (!Y(mArrangeableDimensions) or !Z(mArrangeableDimensions))
		X(box.Pose.Orientation) = 0;
	if (!Z(mArrangeableDimensions) or !X(mArrangeableDimensions))
		Y(box.Pose.Orientation) = 0;
	if (!X(mArrangeableDimensions) or !Y(mArrangeableDimensions))
		Z(box.Pose.Orientation) = 0;

	if (mag(box.Pose.Orientation) == 0)
		box.Pose.Orientation = boost::qvm::identity_quat<double>();
	else
		normalize(box.Pose.Orientation);

	// TODO: Allow setting Gravity, don't just always assume LeftDownBack.
	if (!X(mArrangeableDimensions))
		X(box.Pose.Position) = -X(size)/2 + X(box.Size)/2;
	if (!Y(mArrangeableDimensions))
		Y(box.Pose.Position) = -Y(size)/2 + Y(box.Size)/2;
	if (!Z(mArrangeableDimensions))
		Z(box.Pose.Position) = -Z(size)/2 + Z(box.Size)/2;
}

void FreeformContainer::UpdateSizeConstraints()
{
	constexpr auto zeroLength = Length::from_value(0);

	// TODO: Should this be...
	// MinSize = widgets.Size.sum()
	// PrfSize = MinSize
	// MaxSize = (inf, inf, inf)
	// ...?

	const auto &current = GetWidgets();

	auto minX = zeroLength, maxX = zeroLength, sizeX = zeroLength;
	auto minY = zeroLength, maxY = zeroLength, sizeY = zeroLength;
	auto minZ = zeroLength, maxZ = zeroLength, sizeZ = zeroLength;

	for (auto &&someWidget : current)
	{
		auto &&somePosition = someWidget->GetPose().Position;
		auto &&someSize = GetArrangementSize(someWidget);
		auto &&someSizeHalf = someSize/2;

		minX = min(minX, X(somePosition) - X(someSizeHalf));
		maxX = max(maxX, X(somePosition) + X(someSizeHalf));
		sizeX = max(sizeX, X(someSize));

		minY = min(minY, Y(somePosition) - Y(someSizeHalf));
		maxY = max(maxY, Y(somePosition) + Y(someSizeHalf));
		sizeY = max(sizeY, Y(someSize));

		minZ = min(minZ, Z(somePosition) - Z(someSizeHalf));
		maxZ = max(maxZ, Z(somePosition) + Z(someSizeHalf));
		sizeZ = max(sizeZ, Z(someSize));
	}

	SetMinimumSize(sizeX, sizeY, sizeZ);

	SetPreferredSize
	(
		max(abs(minX), abs(maxX)),
		max(abs(minY), abs(maxY)),
		max(abs(minZ), abs(maxZ))
	);
}

void FreeformContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, true);
	SetWidgetUserMovable(widget, true);

	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Preferred:
			SetWidgetProgrammerResizableDimensions(widget, false, false, false);
			SetWidgetUserResizableDimensions(widget, false, false, false);
			return;
		case SizeMode::Manual:
			SetWidgetProgrammerResizableDimensions(widget, true, true, true);
			SetWidgetUserResizableDimensions(widget, true, true, true);
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}

void FreeformContainer::UpdateWidgetSize(Widget *widget)
{
	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Preferred:
			SetArrangementSize(widget, GetPreferredArrangementSize(widget));
			ConstrainWidget(widget);
			return;
		case SizeMode::Manual:
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}

vec<bool, 3> FreeformContainer::GetArrangeableDimensions() const
{
	return mArrangeableDimensions;
}

void FreeformContainer::SetArrangeableDimensions(vec<bool, 3> arrangeableDimensions)
{
	mArrangeableDimensions = arrangeableDimensions;

	for (auto widget : GetWidgets())
		ConstrainWidget(widget);
}
