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

#ifndef Kros_XrUi_Widgets_Features_TableEntry_hpp
#define Kros_XrUi_Widgets_Features_TableEntry_hpp

#include <Kros/Utils/deref.hpp>

#include "Feature.hpp"
#include "detail/TableEntryImpl.hpp"

namespace Kros::XrUi::Widgets::Features
{
	template <typename Collection>
	class Table;

	template <typename Iterator>
	class TableAttribute;

	/*
		TODO: Should TableEntry be a feature of Iterator, or collection item value?

		Would being a Feature of the item value make drag-and-drop easier to implement in the future?
	*/

	template <typename Iterator>
	class TableEntry :
		public WrapperFeature<Iterator, detail::TableEntryImpl>
	{
		template <typename>
		friend class Features::Table;

		public:
			TableEntry(const TableEntry&) = delete;
			TableEntry(TableEntry&&) = delete;

			size_t GetIndex() const;
		private:
			using Item = typename std::decay_t<decltype(*std::declval<Iterator>())>;

			struct CellInfo
			{
				std::unique_ptr<Widget> Cell;
				boost::signals2::scoped_connection SizeConstraintsChangedConnection;

				CellInfo
				(
					std::unique_ptr<Widget> &&cell,
					boost::signals2::scoped_connection sizeConstraintsChangedConnection
				);
			};

			boost::signals2::signal<void(TableAttribute<Iterator> *)> mCellSizeConstraintsChanged;
			size_t mIndex;
			size_t mDuplicateIndex;

			TableEntry(const Iterator& iterator, size_t index, size_t duplicateIndex);
	};

	template <typename Iterator>
	TableEntry<Iterator>::TableEntry(const Iterator& iterator, size_t index, size_t duplicateIndex) :
		WrapperFeature<Iterator, detail::TableEntryImpl>(std::to_string(uint64_t(this)), std::make_shared<Sources::StorageSource<Iterator>>(iterator)),
		mIndex(index),
		mDuplicateIndex(duplicateIndex)
	{
	}

	template <typename Iterator>
	size_t TableEntry<Iterator>::GetIndex() const
	{
		return mIndex;
	}
}

#endif
