#ifndef Unicorn_Xr_Widgets_Features_TableEntry_hpp
#define Unicorn_Xr_Widgets_Features_TableEntry_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Feature.hpp"

#include "Unicorn/Xr/Widgets/Containers/GridPanel.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	template <typename Collection>
	class Table;

	template <typename Iterator>
	class TableEntry :
		public Feature<std::decay_t<decltype(*std::declval<Iterator>())>>
	{
		template <typename>
		friend class Table;

		public:
			Iterator GetIterator() const;
			size_t GetIndex() const;
		private:
			using Item = typename std::decay_t<decltype(*std::declval<Iterator>())>;

			Sources::StorageSource<Iterator> mIteratorSource;
			size_t mIndex;
			size_t mDuplicateIndex;

			TableEntry(const Iterator &iterator, size_t index, size_t duplicateIndex);
	};

	template <typename Iterator>
	TableEntry<Iterator>::TableEntry(const Iterator &iterator, size_t index, size_t duplicateIndex) :
		Feature<Item>(std::to_string(uint64_t(this)), *iterator),
		mIteratorSource(iterator),
		mIndex(index),
		mDuplicateIndex(duplicateIndex)
	{
	}

	template <typename Iterator>
	Iterator TableEntry<Iterator>::GetIterator() const
	{
		return mIteratorSource.GetValue();
	}

	template <typename Iterator>
	size_t TableEntry<Iterator>::GetIndex() const
	{
		return mIndex;
	}
}
}
}
}

#endif
