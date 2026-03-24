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

#ifndef Kros_XrUi_Widgets_Features_detail_TableImpl_hpp
#define Kros_XrUi_Widgets_Features_detail_TableImpl_hpp

#include "Kros/XrUi/Widgets/Containers/LinearContainer.hpp"

namespace Kros::XrUi::Widgets::Features::detail
{
	class TableAttributeImpl;
	class TableHeaderImpl;
	class TableEntryImpl;

	// TODO: The event handling done to layout cells is haphazard. So it's inefficient and probably misses some cases. Fix this.

	class TableImpl :
		public Widget
	{
		friend TableAttributeImpl;
		friend TableEntryImpl;
		friend TableHeaderImpl;

		public:
			// HACK: Pass a getEntryImpl function since TableEntry inherits Feature and can't inherit TableEntryImpl.
			TableImpl(TableEntryImpl* (*getEntryImpl)(Widget*));
			~TableImpl();

			bool GetHeaderIsVisible() const;
			void SetHeaderIsVisible(bool headerVisible);

			size_t GetAttributeCount() const;
			size_t GetEntryCount() const;

			void AddAttribute(size_t index, TableAttributeImpl* attribute);
			void AddEntry(size_t index, Widget* entry);

			void RemoveAttribute(size_t index);
			void RemoveEntry(size_t index);

			void SetCell(TableAttributeImpl* attribute, Widget* entry, std::unique_ptr<Widget> widget);
		private:
			struct AttributeInfo;

			TableEntryImpl* (*mGetEntryImpl)(Widget*);

			std::unique_ptr<Containers::LinearContainer> mAttributesContainer;
			std::unique_ptr<Containers::LinearContainer> mPrimaryContainer;
			std::unique_ptr<Containers::LinearContainer> mEntriesContainer;

			std::unique_ptr<TableHeaderImpl> mHeader;
			std::vector<AttributeInfo> mAttributes;
			std::vector<Widget*> mEntries;

			TableAttributeImpl* GetAttribute(size_t index);
			size_t GetAttributeIndex(TableAttributeImpl* attribute);

			virtual void HandleSizeChanged(const Geometry::Size& oldSize, const Geometry::Size& newSize) override;

			void UpdateSizeConstraints();
			void UpdateCellPoses(TableAttributeImpl* attribute);
	};
}

#endif
