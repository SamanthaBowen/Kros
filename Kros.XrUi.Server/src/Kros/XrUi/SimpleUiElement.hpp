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

// HACK: Prevent problems with cyclic includes.
#include "UiElement.hpp"

#ifndef Kros_XrUi_SimpleUiElement_hpp
#define Kros_XrUi_SimpleUiElement_hpp

namespace Kros::XrUi
{
	namespace detail::Parts
	{
		class WireCube;
	}

	class SimpleUiElement :
		public UiElement
	{
		public:
			SimpleUiElement();
			SimpleUiElement(const Utils::Text::utf8 &name);
			SimpleUiElement(Utils::Text::utf8 &&name);

			virtual ~SimpleUiElement();

			void SetDebugSizeBoxIsVisible(bool isVisible);
		protected:
			boost::qvm::vec<Geometry::Length, 3> GetSize() const;
			void SetSize(boost::qvm::vec<Geometry::Length, 3> size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);

			template <typename Handler>
			boost::signals2::connection AddSizeChangedHandler(Handler &&handler);

			void SetGestureBoundingBox(const Geometry::Box &gestureBoundingBox);
			void SetGestureBoundingBox(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size);

			virtual void HandleSizeChanged
			(
				const boost::qvm::vec<Geometry::Length, 3> &oldSize,
				const boost::qvm::vec<Geometry::Length, 3> &newSize
			) {}
		private:
			using UiElement::SetGestureBoundingBox;

			boost::qvm::vec<Geometry::Length, 3> mSize;
			std::unique_ptr<XrUi::detail::Parts::WireCube> mDebugSizeBox;

			boost::signals2::signal<void (boost::qvm::vec<Geometry::Length, 3>, boost::qvm::vec<Geometry::Length, 3>)> mSizeChanged;

			void OnSizeChanged(boost::qvm::vec<Geometry::Length, 3> oldSize, boost::qvm::vec<Geometry::Length, 3> newSize);
	};

	inline void SimpleUiElement::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3> { width, height, depth });
	}

	template <typename Handler>
	inline boost::signals2::connection SimpleUiElement::AddSizeChangedHandler(Handler &&handler)
	{
		return mSizeChanged.connect(std::forward<Handler>(handler));
	}

	inline void SimpleUiElement::SetGestureBoundingBox
	(
		const Pose &pose,
		const boost::qvm::vec<Geometry::Length, 3> &size
	)
	{
		SetGestureBoundingBox(Geometry::Box(pose, size));
	}
}

#endif
