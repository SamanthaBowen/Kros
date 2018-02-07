#include "GridContainer.hpp"

#include <stdexcept>
#include <Unicorn/Utils/finally.hpp>

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Containers/Space.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

template <typename BaseContainer>
inline GridContainer<BaseContainer>::WidgetInfo::WidgetInfo(const struct Placement &placement, const ContentAlignment &alignment) :
	Placement(placement),
	Alignment(alignment)
{
}

template <typename BaseContainer>
inline GridContainer<BaseContainer>::SliceInfo::SliceInfo() :
	Thickness(0),
	ThicknessMin(0),
	ThicknessPreferred(0)
{
}

template <typename BaseContainer>
void inline GridContainer<BaseContainer>::SliceInfo::UpdateThickness(double thickness, double thicknessMin, double thicknessPreferred, size_t span)
{
	Thickness = max(Thickness, thickness/span);
	ThicknessMin = max(ThicknessMin, thicknessMin/span);
	ThicknessPreferred = max(ThicknessPreferred, thicknessPreferred/span);
}

template <typename BaseContainer>
GridContainer<BaseContainer>::GridContainer(const utf8 &name) :
	BaseContainer(name),
	mGravity(ContentAlignment::Center),
	mAlteringLayout(false)
{
}

template <typename BaseContainer>
GridContainer<BaseContainer>::~GridContainer()
{
}

template <typename BaseContainer>
ContentAlignment GridContainer<BaseContainer>::GetGravity() const
{
	return mGravity;
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::SetGravity(ContentAlignment gravity)
{
	mGravity = gravity;
	UpdatePlacement();
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::AddWidget(const shared_ptr<Widget> &widget, const Placement &placement, ContentAlignment alignment)
{
	if ((placement.Span[0] <= 0) || (placement.Span[1] <= 0) || (placement.Span[2] <= 0))
		throw logic_error("Widget placement in Grid must have non-zero span.");

	if (widget)
	{
		mInfosByWidget.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple(Placement{{0, 0, 0}, {0, 0, 0}}, alignment)
		);
	}

	SetWidgetPlacement(widget, placement, false);

	if (widget)
		BaseContainer::AddWidgetInternal(widget);

	UpdateLayout();
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::RemoveWidget(shared_ptr<Widget> widget)
{
	RemoveWidgetImpl(widget, true);
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::SetWidgetPlacement(const shared_ptr<Widget> &widget, const Placement &placement, bool updateLayout)
{
	if ((placement.Span[0] <= 0) || (placement.Span[1] <= 0) || (placement.Span[2] <= 0))
		throw logic_error("Widget placement in Grid must have non-zero span.");

	if (mInfosByWidget.count(widget))
	{
		auto oldSpace = mInfosByWidget.at(widget).Placement;

		auto pBegin = oldSpace.Index[0];
		auto pEnd = pBegin + oldSpace.Span[0];
		auto sBegin = oldSpace.Index[1];
		auto sEnd = sBegin + oldSpace.Span[1];
		auto tBegin = oldSpace.Index[2];
		auto tEnd = tBegin + oldSpace.Span[2];

		for (size_t p = pBegin; p < pEnd; ++p)
		{
			for (size_t s = sBegin; s < sEnd; ++s)
			{
				for (size_t t = tBegin; t < tEnd; ++t)
					mWidgetsIndexed.erase({p, s, t});
			}
		}
	}

	if (widget)
		mInfosByWidget.at(widget).Placement = placement;

	{
		auto pBegin = placement.Index[0];
		auto pEnd = pBegin + placement.Span[0];
		auto sBegin = placement.Index[1];
		auto sEnd = sBegin + placement.Span[1];
		auto tBegin = placement.Index[2];
		auto tEnd = tBegin + placement.Span[2];

		for (size_t p = pBegin; p < pEnd; ++p)
		{
			for (size_t s = sBegin; s < sEnd; ++s)
			{
				for (size_t t = tBegin; t < tEnd; ++t)
				{
					if (mWidgetsIndexed.count({p, s, t}))
						RemoveWidgetImpl(mWidgetsIndexed.at({p, s, t}), updateLayout);

					if (widget)
						mWidgetsIndexed.emplace(array<size_t, 3>{p, s, t}, widget);
				}
			}
		}
	}
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::RemoveWidgetImpl(shared_ptr<Widget> widget, bool updateLayout)
{
	if (mInfosByWidget.count(widget))
	{
		auto placement = mInfosByWidget.at(widget).Placement;

		auto pBegin = placement.Index[0];
		auto pEnd = pBegin + placement.Span[0];
		auto sBegin = placement.Index[1];
		auto sEnd = sBegin + placement.Span[1];
		auto tBegin = placement.Index[2];
		auto tEnd = tBegin + placement.Span[2];

		for (size_t p = pBegin; p < pEnd; ++p)
		{
			for (size_t s = sBegin; s < sEnd; ++s)
			{
				for (size_t t = tBegin; t < tEnd; ++t)
					mWidgetsIndexed.erase({p, s, t});
			}
		}

		mInfosByWidget.erase(widget);
		BaseContainer::RemoveWidgetInternal(widget);

		if (updateLayout)
			UpdateLayout();
	}
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::UpdateLayout()
{
	if (mAlteringLayout)
		return;

	mAlteringLayout = true;
	finally f([this](){ mAlteringLayout = false; });

	auto flow = BaseContainer::GetFlow();
	auto pSzDir = flow.GetPrimaryPositivePhysicalVector();
	auto sSzDir = flow.GetSecondaryPositivePhysicalVector();
	auto tSzDir = flow.GetTertiaryPositivePhysicalVector();

	size_t pCount = 0, sCount = 0, tCount = 0;
	for (const auto &infoByWidget : mInfosByWidget)
	{
		const auto &placement = infoByWidget.second.Placement;

		pCount = max(pCount, placement.Index[0] + placement.Span[0]);
		sCount = max(sCount, placement.Index[1] + placement.Span[1]);
		tCount = max(tCount, placement.Index[2] + placement.Span[2]);
	}

	mSlicesPrimary.clear();
	mSlicesSecondary.clear();
	mSlicesTertiary.clear();
	mSlicesPrimary.reserve(pCount);
	mSlicesSecondary.reserve(sCount);
	mSlicesTertiary.reserve(tCount);

	// For each "row".
	for (size_t p = 0; p < pCount; ++p)
	{
		while (mSlicesPrimary.size() <= p)
			mSlicesPrimary.emplace_back();

		// For each "column".
		for (size_t s = 0; s < sCount; ++s)
		{
			while (mSlicesSecondary.size() <= s)
				mSlicesSecondary.emplace_back();

			// For each "layer".
			for (size_t t = 0; t < tCount; ++t)
			{
				while (mSlicesTertiary.size() <= t)
					mSlicesTertiary.emplace_back();

				if (mWidgetsIndexed.count({p, s, t}))
				{
					const auto &widget = mWidgetsIndexed.at({p, s, t});
					const auto widgetSize = BaseContainer::GetArrangementSize(widget);
					const auto widgetSizeMin = BaseContainer::GetMinimumArrangementSize(widget);
					const auto widgetSizePrf = BaseContainer::GetPreferredArrangementSize(widget);
					const auto &span = mInfosByWidget.at(widget).Placement.Span;

					// Avoid multi-counting by dividing by span.
					mSlicesPrimary[p].UpdateThickness(dot(pSzDir, widgetSize), dot(pSzDir, widgetSizeMin), dot(pSzDir, widgetSizePrf), span[0]);
					mSlicesSecondary[s].UpdateThickness(dot(sSzDir, widgetSize), dot(sSzDir, widgetSizeMin), dot(sSzDir, widgetSizePrf), span[1]);
					mSlicesTertiary[t].UpdateThickness(dot(tSzDir, widgetSize), dot(tSzDir, widgetSizeMin), dot(tSzDir, widgetSizePrf), span[2]);
				}
			}
		}
	}

	const auto size = BaseContainer::GetSize();
	vec<double, 3> sizeMinLogical { 0, 0, 0 };
	vec<double, 3> sizePrfLogical { 0, 0, 0 };

	vec<double, 3> sizeLogicalDivided
	{
		dot(pSzDir, size)/mSlicesPrimary.size(),
		dot(sSzDir, size)/mSlicesSecondary.size(),
		dot(tSzDir, size)/mSlicesTertiary.size()
	};

	for (auto &slice : mSlicesPrimary)
	{
		X(sizeMinLogical) += slice.ThicknessMin;
		X(sizePrfLogical) += slice.ThicknessPreferred;
		// TODO: slice.ThicknessMax = X(sizeLogicalDivided);
	}
	for (auto &slice : mSlicesSecondary)
	{
		Y(sizeMinLogical) += slice.ThicknessMin;
		Y(sizePrfLogical) += slice.ThicknessPreferred;
		// TODO: slice.ThicknessMax = Y(sizeLogicalDivided);
	}
	for (auto &slice : mSlicesTertiary)
	{
		Z(sizeMinLogical) += slice.ThicknessMin;
		Z(sizePrfLogical) += slice.ThicknessPreferred;
		// TODO: slice.ThicknessMax = Z(sizeLogicalDivided);
	}

	BaseContainer::SetMinimumSize(pSzDir*X(sizeMinLogical) + sSzDir*Y(sizeMinLogical) + tSzDir*Z(sizeMinLogical));
	BaseContainer::SetPreferredSize(pSzDir*X(sizePrfLogical) + sSzDir*Y(sizePrfLogical) + tSzDir*Z(sizePrfLogical));

	UpdatePlacement();

	mAlteringLayout = false;
}

namespace
{
	inline vec<double, 3> cwise_product(const vec<double, 3> &a, const vec<double, 3> &b)
	{
		return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
	}
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::UpdatePlacement()
{
	// TODO: Use a finally to set mAlteringLayout to false.
	if (mAlteringPlacement)
		return;

	mAlteringPlacement = true;
	finally f([this](){ mAlteringPlacement = false; });

	const auto flow = BaseContainer::GetFlow();
	const auto dirP = flow.GetPrimaryPhysicalVector();
	const auto dirS = flow.GetSecondaryPhysicalVector();
	const auto dirT = flow.GetTertiaryPhysicalVector();
	const auto dirPs = flow.GetPrimaryPositivePhysicalVector();
	const auto dirSs = flow.GetSecondaryPositivePhysicalVector();
	const auto dirTs = flow.GetTertiaryPositivePhysicalVector();

	const auto gravityXyz = GetGravity().GetXYZ(flow);
	const auto size = BaseContainer::GetSize();

	vec<double, 3> gridSizeLogical { 0, 0, 0 };

	for (size_t p = 0; p < mSlicesPrimary.size(); ++p)
		X(gridSizeLogical) += mSlicesPrimary[p].Thickness;
	for (size_t s = 0; s < mSlicesSecondary.size(); ++s)
		Y(gridSizeLogical) += mSlicesSecondary[s].Thickness;
	for (size_t t = 0; t < mSlicesTertiary.size(); ++t)
		Z(gridSizeLogical) += mSlicesTertiary[t].Thickness;

	const auto gridSize =
		dirPs*X(gridSizeLogical) +
		dirSs*Y(gridSizeLogical) +
		dirTs*Z(gridSizeLogical);

	const auto gridOffset =
		(cwise_product(size - gridSize, gravityXyz) - cwise_product(gridSize, dirP + dirS + dirT))/2;

	for (const auto &infoByWidget : mInfosByWidget)
	{
		const auto &widget = infoByWidget.first;
		const auto &info = infoByWidget.second;
		const auto &placement = info.Placement;
		vec<double, 3> widgetSizeLogical { 0, 0, 0 };
		vec<double, 3> widgetOffsetLogical { 0, 0, 0 };

		// HACK: When UpdatePlacement gets called before UpdateLayout, slices may be missing. Return early if so.
		if (mSlicesPrimary.size() < placement.Index[0] + placement.Span[0])
			return;
		if (mSlicesSecondary.size() < placement.Index[1] + placement.Span[1])
			return;
		if (mSlicesTertiary.size() < placement.Index[2] + placement.Span[2])
			return;

		for (size_t p = 0; p < placement.Index[0]; ++p)
			X(widgetOffsetLogical) += mSlicesPrimary[p].Thickness;
		for (size_t p = placement.Index[0]; p < placement.Index[0] + placement.Span[0]; ++p)
			X(widgetSizeLogical) += mSlicesPrimary[p].Thickness;
		for (size_t s = 0; s < placement.Index[1]; ++s)
			Y(widgetOffsetLogical) += mSlicesSecondary[s].Thickness;
		for (size_t s = placement.Index[1]; s < placement.Index[1] + placement.Span[1]; ++s)
			Y(widgetSizeLogical) += mSlicesSecondary[s].Thickness;
		for (size_t t = 0; t < placement.Index[2]; ++t)
			Z(widgetOffsetLogical) += mSlicesTertiary[t].Thickness;
		for (size_t t = placement.Index[2]; t < placement.Index[2] + placement.Span[2]; ++t)
			Z(widgetSizeLogical) += mSlicesTertiary[t].Thickness;

		widgetOffsetLogical += widgetSizeLogical/2;

		const vec<double, 3> widgetSize =
			dirPs*X(widgetSizeLogical) +
			dirSs*Y(widgetSizeLogical) +
			dirTs*Z(widgetSizeLogical);

		vec<double, 3> widgetOffset =
			dirP*X(widgetOffsetLogical) +
			dirS*Y(widgetOffsetLogical) +
			dirT*Z(widgetOffsetLogical);

		widgetOffset += gridOffset;

		BaseContainer::SetArrangementBox(widget, widgetOffset, widgetSize);
	}

	mAlteringPlacement = false;
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
{
	if (oldSize != newSize)
		UpdatePlacement();
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow)
{
	UpdateLayout();
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::UpdateCompartment(const shared_ptr<Widget> &widget, const shared_ptr<Compartment> &compartment)
{
	if (BaseContainer::GetAllowUserArrangement())
	{
		compartment->SetFenceVisible(true);
		compartment->SetAllowUserMovement(false);
		compartment->SetAllowUserResizing(false);
	}
	else
	{
		compartment->SetFenceVisible(false);
		compartment->SetAllowUserMovement(false);
		compartment->SetAllowUserResizing(false);
	}
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::HandleCompartmentMoved(const shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose)
{
	if (BaseContainer::GetCompartment(widget)->GetGrabbed())
		UpdatePlacement();
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::HandleCompartmentResized(const shared_ptr<Widget> &widget, const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	UpdateLayout();
}

template <typename BaseContainer>
void GridContainer<BaseContainer>::HandleCompartmentReleased(const shared_ptr<Widget> &widget)
{
	UpdatePlacement();
}

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
namespace detail
{
	template class GridContainer<Panel>;
	template class GridContainer<Space>;
}
}
}
}
}
