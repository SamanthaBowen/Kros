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

#ifndef Kros_XrUi_LayerFrame_hpp
#define Kros_XrUi_LayerFrame_hpp

#include <unordered_map>

#include "LayerViewImage.hpp"
#include "Geometry/Space.hpp"

namespace Kros::XrUi
{
	class View;

	//! \brief Holds a rendered image of a Layer for each View of a Viewer.
	class LayerFrame
	{
		public:
			LayerFrame(LayerFrame &&obj);

			//! \brief Construct a empty frame with the given origin Space.
			LayerFrame(Geometry::Space space);

			LayerFrame &operator =(LayerFrame &&rhs);

			//! \brief Get the origin Space of the LayerViewImages.
			Geometry::Space GetSpace() const;

			//! \brief Get the image of the given View.
			LayerViewImage &GetViewImage(const View *view);

			//! \brief Get the image of the given View.
			const LayerViewImage &GetViewImage(const View *view) const;

			//! \brief Set or add an image for the given View.
			void SetViewImage(const View *view, LayerViewImage image);

			//! \brief Remove the image for the given View.
			void RemoveViewImage(const View *view);
		private:
			Geometry::Space mSpace;
			std::unordered_map<const View *, LayerViewImage> mViews;
	};

	inline LayerFrame::LayerFrame(LayerFrame &&obj) :
		mSpace(std::move(obj.mSpace)),
		mViews(std::move(obj.mViews))
	{
	}

	inline LayerFrame::LayerFrame(Geometry::Space space) :
		mSpace(std::move(space))
	{
	}

	inline LayerFrame &LayerFrame::operator =(LayerFrame && rhs)
	{
		std::swap(mSpace, rhs.mSpace);
		std::swap(mViews, rhs.mViews);

		return *this;
	}

	inline Geometry::Space LayerFrame::GetSpace() const
	{
		return mSpace;
	}

	inline LayerViewImage &LayerFrame::GetViewImage(const View *view)
	{
		return mViews.at(view);
	}

	inline const LayerViewImage &LayerFrame::GetViewImage(const View *view) const
	{
		return mViews.at(view);
	}

	inline void LayerFrame::SetViewImage(const View *view, LayerViewImage image)
	{
		if (mViews.count(view))
			mViews.at(view) = std::move(image);
		else
			mViews.emplace(view, std::move(image));
	}

	inline void LayerFrame::RemoveViewImage(const View *view)
	{
		mViews.erase(view);
	}
}

#endif
