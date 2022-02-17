#ifndef Kros_XrUi_Widgets_Features_detail_TableEntryImpl_hpp
#define Kros_XrUi_Widgets_Features_detail_TableEntryImpl_hpp

#include "TableImpl.hpp"

namespace Kros::XrUi::Widgets::Features::detail
{
	class TableEntryImpl :
		public Widget
	{
		friend TableImpl;
		friend TableAttributeImpl;

		public:
			TableEntryImpl();
			~TableEntryImpl();

			void AddCell(size_t index);
			void RemoveCell(size_t index);
			void UpdateCellPose(size_t index);
		private:
			struct CellInfo;

			TableImpl* mTable;
			std::vector<CellInfo> mCells;

			Widget* GetCell(size_t index);
			void SetCell(size_t index, std::unique_ptr<Widget> cell);
			void UpdateCellSize(size_t index);

			void HandleCellSemiresolvedArrangmentSizeChanged(Widget* cell);
			void HandleCellSizeConstraintsChanged(Widget* cell);
			void UpdateSizeConstraints();
	};
}

#endif
