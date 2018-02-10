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

		private:
			TableEntry(const TItem &item);
	};

	template <typename TItem>
	TableEntry<TItem>::TableEntry(const TItem &item) :
		Feature<TItem>(std::to_string(uint64_t(this)), item)
	{
	}
}
}
}
}

#endif
