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
	class TableAttribute;

	template <typename Iterator>
	class TableEntry :
		public Feature<std::decay_t<decltype(*std::declval<Iterator>())>>
	{
		template <typename>
		friend class Features::Table;

		public:
			TableEntry(const TableEntry &) = delete;
			TableEntry(TableEntry &&) = delete;

			Iterator GetIterator() const;
			size_t GetIndex() const;
		private:
			using Item = typename std::decay_t<decltype(*std::declval<Iterator>())>;

			struct CellInfo
			{
				std::shared_ptr<Widget> Widget;
				boost::signals2::scoped_connection SizeSpecsChangedConnection;

				CellInfo
				(
					const std::shared_ptr<class Widget> &widget,
					boost::signals2::scoped_connection sizeSpecsChangedConnection
				);
			};

			boost::signals2::signal<void(TableAttribute<Iterator> *)> mCellSizeSpecsChanged;
			Sources::StorageSource<Iterator> mIteratorSource;
			size_t mIndex;
			size_t mDuplicateIndex;

			std::unordered_map<TableAttribute<Iterator> *, CellInfo> mCellInfos;

			TableEntry(const Iterator &iterator, size_t index, size_t duplicateIndex);

			void AddCell(TableAttribute<Iterator> *attribute, const std::shared_ptr<Widget> &cell);
			void RemoveCell(TableAttribute<Iterator> *attribute);

			void SetSizeSpecs(const SizeSpecs &sizeSpecs);
	};

	template <typename Iterator>
	inline TableEntry<Iterator>::CellInfo::CellInfo
	(
		const std::shared_ptr<class Widget> &widget,
		boost::signals2::scoped_connection sizeSpecsChangedConnection
	) :
		Widget(widget),
		SizeSpecsChangedConnection(std::move(sizeSpecsChangedConnection))
	{
	}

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

	template <typename Iterator>
	void TableEntry<Iterator>::AddCell(TableAttribute<Iterator> *attribute, const std::shared_ptr<Widget> &cell)
	{
		Feature<Item>::AddChild(cell);

		mCellInfos.emplace
		(
			std::piecewise_construct,
			std::make_tuple(attribute),
			std::make_tuple
			(
				cell,
				cell->AddSizeSpecsChangedHandler
				(
					[this, attribute](auto &&, auto &&)
					{
						mCellSizeSpecsChanged(attribute);
					}
				)
			)
		);
	}

	template <typename Iterator>
	void TableEntry<Iterator>::RemoveCell(TableAttribute<Iterator> *attribute)
	{
		if (mCellInfos.count(attribute))
		{
			auto cell = mCellInfos.at(attribute).Widget;

			mCellInfos.erase(attribute);
			Feature<Item>::RemoveChild(cell);
		}
	}

	template <typename Iterator>
	void TableEntry<Iterator>::SetSizeSpecs(const SizeSpecs &sizeSpecs)
	{
		Widget::SetSizeSpecs(sizeSpecs);
	}
}
}
}
}

#endif
