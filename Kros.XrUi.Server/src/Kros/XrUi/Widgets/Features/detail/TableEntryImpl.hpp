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
