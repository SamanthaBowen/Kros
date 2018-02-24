#ifndef Unicorn_Xr_Widgets_Features_TableHeader_hpp
#define Unicorn_Xr_Widgets_Features_TableHeader_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"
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
	class TableAttribute;

	namespace detail
	{
		template <typename Iterator>
		class TableHeader :
			public Widget
		{
			template <typename>
			friend class Features::Table;

			private:
				std::unordered_map<const TableAttribute<Iterator> *, std::shared_ptr<Widget>> mCells;

				TableHeader() = default;

				void AddCell(const TableAttribute<Iterator> *attribute, const std::shared_ptr<Widget> &cell);
				void RemoveCell(const TableAttribute<Iterator> *attribute);
		};

		template <typename Iterator>
		void TableHeader<Iterator>::AddCell(const TableAttribute<Iterator> *attribute, const std::shared_ptr<Widget> &cell)
		{
			Widget::AddChild(cell);
			mCells.emplace(attribute, cell);
		}

		template <typename Iterator>
		void TableHeader<Iterator>::RemoveCell(const TableAttribute<Iterator> *attribute)
		{
			if (mCells.count(attribute))
			{
				auto cell = mCells.at(attribute);

				mCells.erase(attribute);
				Widget::RemoveChild(cell);
			}
		}
	}
}
}
}
}

#endif
