#ifndef Unicorn_Xr_LayerFrame_hpp
#define Unicorn_Xr_LayerFrame_hpp

#include <unordered_map>

#include "LayerViewImage.hpp"
#include "Geometry/Space.hpp"

namespace Unicorn::Xr
{
	class View;

	/*!
		\brief Holds a rendered image of a Layer for each View of a Viewer.
	*/
	class LayerFrame
	{
		public:
			LayerFrame(LayerFrame &&obj);
			LayerFrame(Geometry::Space space);

			LayerFrame &operator =(LayerFrame &&rhs);

			Geometry::Space GetSpace() const;

			LayerViewImage &GetViewImage(const View *view);
			const LayerViewImage &GetViewImage(const View *view) const;

			void SetViewImage(const View *view, LayerViewImage image);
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
