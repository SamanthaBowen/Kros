#include "FreeformContainer.hpp"

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Containers/SpaceContainer.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

template <typename BaseContainer>
FreeformContainer<BaseContainer>::FreeformContainer(const utf8 &name) :
	BaseContainer(name)
{
}

template <typename BaseContainer>
FreeformContainer<BaseContainer>::~FreeformContainer()
{
}

namespace
{
	template <typename T>
	inline T *get_raw(T *ptr)
	{
		return ptr;
	}

	template <typename T>
	inline T *get_raw(const shared_ptr<T> &ptr)
	{
		return ptr.get();
	}
}

template <typename BaseContainer>
template <typename WPtr>
void FreeformContainer<BaseContainer>::AddWidgetImpl(WPtr widget, bool keepBox)
{
	constexpr auto zeroLen = Length::from_value(0);

	if (!keepBox)
	{
		auto current = BaseContainer::GetWidgets();

		auto minX = zeroLen, maxX = zeroLen;
		auto minY = zeroLen, maxY = zeroLen;
		auto minZ = zeroLen, maxZ = zeroLen;

		// Accumulate max dimensions occupied.
		for (auto &&someWidget : current)
		{
			auto &&somePosition = someWidget->GetPose().Position;
			auto &&someSizeHalf = BaseContainer::GetArrangementSize(someWidget)/2;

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
			mWidgetInfos.emplace(get_raw(widget), WidgetInfo(SizeMode::Preferred));
		else
			mWidgetInfos.emplace(get_raw(widget), WidgetInfo(SizeMode::Manual));

		BaseContainer::AddWidgetInternal(widget);

		// Maybe we could use UpdateWidgetSize instead... maybe.
		if (widgetIsAutoSized)
			BaseContainer::SetArrangementSize(get_raw(widget), BaseContainer::GetPreferredArrangementSize(get_raw(widget)));

		UpdateWidgetRules(get_raw(widget));

		const auto midX = (minX + maxX)/2;
		const auto midY = (minY + maxY)/2;
		const auto midZ = (minZ + maxZ)/2;

		const auto deltaX = maxX - minX;
		const auto deltaY = maxY - minY;
		const auto deltaZ = maxZ - minZ;

		Pose suggestedPose;
		const auto &addedSize = BaseContainer::GetArrangementSize(get_raw(widget));

		if (deltaX <= deltaY && deltaX <= deltaZ)
		{
			const auto cellWidthDiv2 = X(addedSize)/2;

			if (midX < 0*m)
				suggestedPose = Pose(maxX + cellWidthDiv2, midY, midZ);
			else
				suggestedPose = Pose(minX - cellWidthDiv2, midY, midZ);
		}
		else if (deltaY <= deltaX && deltaY <= deltaZ)
		{
			const auto cellHeightDiv2 = Y(addedSize)/2;

			if (midY < 0*m)
				suggestedPose = Pose(midX, maxY + cellHeightDiv2, midZ);
			else
				suggestedPose = Pose(midX, minY - cellHeightDiv2, midZ);
		}
		else
		{
			const auto cellDepthDiv2 = Z(addedSize)/2;

			if (midZ < 0*m)
				suggestedPose = Pose(midX, midY, maxZ + cellDepthDiv2);
			else
				suggestedPose = Pose(midX, midY, minZ - cellDepthDiv2);
		}

		auto box = Box(suggestedPose, addedSize);
		BaseContainer::Constrict(box);
		BaseContainer::SetArrangementPose(get_raw(widget), box.Pose);
	}
	else
	{
		BaseContainer::AddWidgetInternal(widget);
		mWidgetInfos.emplace(get_raw(widget), WidgetInfo(SizeMode::Manual));
		UpdateWidgetRules(get_raw(widget));
	}

	UpdateSizeSpecs();
}

template <typename BaseContainer>
template <typename WPtr>
void FreeformContainer<BaseContainer>::AddWidgetImpl(WPtr widget, SizeMode sizeMode)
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

template <typename BaseContainer>
template <typename WPtr>
void FreeformContainer<BaseContainer>::AddWidgetImpl(WPtr widget, const Box &box)
{
	BaseContainer::AddWidgetInternal(widget);
	mWidgetInfos.emplace(get_raw(widget), WidgetInfo(SizeMode::Manual));

	Box box2 = box;
	BaseContainer::Constrict(box2);
	BaseContainer::SetArrangementBox(get_raw(widget), box2);
	UpdateSizeSpecs();
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::RemoveWidget(Widget *widget)
{
	mWidgetInfos.erase(widget);
	BaseContainer::RemoveWidgetInternal(widget);
	UpdateSizeSpecs();
}

template <typename BaseContainer>
typename FreeformContainer<BaseContainer>::SizeMode FreeformContainer<BaseContainer>::GetWidgetSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).SizeMode;
}

namespace
{
	bool is_defined(typename FreeformContainer<Panel>::SizeMode obj)
	{
		switch (obj)
		{
			case FreeformContainer<Panel>::SizeMode::Manual:
			case FreeformContainer<Panel>::SizeMode::Preferred:
				return true;
		}

		return false;
	}

	bool is_defined(typename FreeformContainer<SpaceContainer>::SizeMode obj)
	{
		switch (obj)
		{
			case FreeformContainer<SpaceContainer>::SizeMode::Manual:
			case FreeformContainer<SpaceContainer>::SizeMode::Preferred:
				return true;
		}

		return false;
	}
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::SetWidgetSizeMode(Widget *widget, SizeMode sizeMode)
{
	if (sizeMode != SizeMode::Manual && widget->GetIsAutoSized())
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (!is_defined(sizeMode))
		throw invalid_argument("Invalid enum value.");

	mWidgetInfos.at(widget).SizeMode = sizeMode;
	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	for (auto &&widgetInfoPair : mWidgetInfos)
		ConstrainWidget(widgetInfoPair.first);
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs)
{
	UpdateWidgetSize(widget);
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(widget, SizeMode::Manual);
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::HandleWidgetMovedOrResized(Widget *widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	if (!BaseContainer::GetCompartment(widget)->GetGrabbed())
	{
		ConstrainWidget(widget);
		UpdateSizeSpecs();
	}
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::HandleWidgetReleased(Widget *widget)
{
	ConstrainWidget(widget);
	UpdateSizeSpecs();
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::ConstrainWidget(Widget *widget)
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	const auto containerSize = BaseContainer::GetSize();
	const auto containerHalfSize = containerSize/2;

	const auto minX = -X(containerHalfSize);
	const auto maxX = X(containerHalfSize);
	const auto minY = -Y(containerHalfSize);
	const auto maxY = Y(containerHalfSize);
	const auto minZ = -Z(containerHalfSize);
	const auto maxZ = Z(containerHalfSize);

	const auto &containerBox = Box(Pose(), containerSize);

	auto box = BaseContainer::GetArrangementBox(widget);
	BaseContainer::Constrict(box);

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

		BaseContainer::SetArrangementPose(widget, box.Pose);
	}
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::UpdateSizeSpecs()
{
	constexpr auto zeroLength = Length::from_value(0);

	// TODO: Should this be...
	// MinSize = widgets.Size.sum()
	// PrfSize = MinSize
	// MaxSize = (inf, inf, inf)
	// ...?

	const auto &current = BaseContainer::GetWidgets();

	auto minX = zeroLength, maxX = zeroLength, sizeX = zeroLength;
	auto minY = zeroLength, maxY = zeroLength, sizeY = zeroLength;
	auto minZ = zeroLength, maxZ = zeroLength, sizeZ = zeroLength;

	for (auto &&someWidget : current)
	{
		auto &&somePosition = someWidget->GetPose().Position;
		auto &&someSize = BaseContainer::GetArrangementSize(someWidget);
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

	BaseContainer::SetMinimumSize(sizeX, sizeY, sizeZ);

	BaseContainer::SetPreferredSize
	(
		max(abs(minX), abs(maxX)),
		max(abs(minY), abs(maxY)),
		max(abs(minZ), abs(maxZ))
	);
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::UpdateWidgetRules(Widget *widget)
{
	BaseContainer::SetWidgetProgrammerMovable(widget, true);
	BaseContainer::SetWidgetUserMovable(widget, true);

	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Preferred:
			BaseContainer::SetWidgetProgrammerResizableDimensions(widget, false, false, false);
			BaseContainer::SetWidgetUserResizableDimensions(widget, false, false, false);
			return;
		case SizeMode::Manual:
			BaseContainer::SetWidgetProgrammerResizableDimensions(widget, true, true, true);
			BaseContainer::SetWidgetUserResizableDimensions(widget, true, true, true);
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}

template <typename BaseContainer>
void FreeformContainer<BaseContainer>::UpdateWidgetSize(Widget *widget)
{
	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Preferred:
			BaseContainer::SetArrangementSize(widget, BaseContainer::GetPreferredArrangementSize(widget));
			ConstrainWidget(widget);
			return;
		case SizeMode::Manual:
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}

namespace Unicorn::Xr::Widgets::Containers::detail
{
	template class FreeformContainer<Panel>;
	template void FreeformContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, bool);
	template void FreeformContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, SizeMode);
	template void FreeformContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, const Box &);
	template void FreeformContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget>&>(const shared_ptr<Widget>&, bool);
	template void FreeformContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget>&>(const shared_ptr<Widget>&, SizeMode);
	template void FreeformContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget>&>(const shared_ptr<Widget>&, const Box &);

	template class FreeformContainer<SpaceContainer>;
	template void FreeformContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, bool);
	template void FreeformContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, SizeMode);
	template void FreeformContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, const Box &);
	template void FreeformContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget>&>(const shared_ptr<Widget>&, bool);
	template void FreeformContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget>&>(const shared_ptr<Widget>&, SizeMode);
	template void FreeformContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget>&>(const shared_ptr<Widget>&, const Box &);
}
