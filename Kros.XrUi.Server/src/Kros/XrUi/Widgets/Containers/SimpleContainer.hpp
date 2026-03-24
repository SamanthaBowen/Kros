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

#ifndef Kros_XrUi_Widgets_Containers_SimpleContainer_hpp
#define Kros_XrUi_Widgets_Containers_SimpleContainer_hpp

#include "Container.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	class SimpleContainer :
		public Container
	{
		protected:
			SimpleContainer(Utils::Text::utf8 name);

			void InvalidateLayoutWidgetConstraints(const Widget *widget);
			void InvalidateLayoutTotalConstraints();
			void InvalidateLayoutSizes();
			void InvalidateLayoutPlacements();

			// HACK: Protected instead of private to allow Popup to inherit FilledContainer.
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			int mLayoutConstraintsFreezes;
			int mLayoutSizesFreezes;
			int mLayoutPlacementsFreezes;
			bool mLayoutTotalConstraintsValid;
			bool mLayoutSizesValid;
			bool mLayoutPlacementsValid;

			boost::signals2::scoped_connection mIsPresentedEffectiveChangedConnection;

			virtual void UpdateLayoutWidgetConstraints(const Widget *widget) = 0;
			virtual void UpdateLayoutTotalConstraints() = 0;
			virtual void UpdateLayoutSizes() = 0;
			virtual void UpdateLayoutPlacements() = 0;

			virtual void FreezeLayoutConstraintsImpl() override final;
			virtual void FreezeLayoutSizesImpl() override final;
			virtual void FreezeLayoutPlacementsImpl() override final;
			virtual void ThawLayoutConstraintsImpl() override final;
			virtual void ThawLayoutSizesImpl() override final;
			virtual void ThawLayoutPlacementsImpl() override final;

			virtual void HandleArrangementSizeConstraintsChanged
			(
				Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangmentSizeConstraints
			)
			override final;

			virtual void HandleArrangementSemiresolvedSizeChanged
			(
				Widget *widget,
				const Styling::SizeSemiresolved& oldSemiresolvedSize, const Styling::SizeSemiresolved& newSemiresolvedSize
			)
			override final;

			void HandleEffectiveIsPresentedChanged(bool newEffectiveIsPresented);
	};
}

#endif
