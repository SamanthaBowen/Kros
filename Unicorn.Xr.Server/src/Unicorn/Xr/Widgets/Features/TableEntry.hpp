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
	template <typename TCollection, typename TItem>
	class Table;

	template <typename TItem>
	class TableEntry :
		public Feature<TItem>
	{
		template <typename, typename>
		friend class Table;

		public:
			size_t GetIndex() const;
		private:
			size_t mIndex;

			TableEntry(const TItem &item, size_t index);
			void SetIndex(size_t index);
	};

	template <typename TItem>
	TableEntry<TItem>::TableEntry(const TItem &item, size_t index) :
		Feature<TItem>(std::to_string(uint64_t(this)), item),
		mIndex(index)
	{
	}

	template <typename TItem>
	size_t TableEntry<TItem>::GetIndex() const
	{
		return mIndex;
	}

	template <typename TItem>
	void TableEntry<TItem>::SetIndex(size_t index)
	{
		mIndex = index;
	}
}
}
}
}

#endif
