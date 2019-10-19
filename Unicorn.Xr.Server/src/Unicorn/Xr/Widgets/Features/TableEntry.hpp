#ifndef Unicorn_Xr_Widgets_Features_TableEntry_hpp
#define Unicorn_Xr_Widgets_Features_TableEntry_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Feature.hpp"

namespace Unicorn::Xr::Widgets::Features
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
				std::unique_ptr<Widget> Cell;
				boost::signals2::scoped_connection SizeConstraintsChangedConnection;

				CellInfo
				(
					std::unique_ptr<Widget> &&cell,
					boost::signals2::scoped_connection sizeConstraintsChangedConnection
				);
			};

			boost::signals2::signal<void(TableAttribute<Iterator> *)> mCellSizeConstraintsChanged;
			Sources::StorageSource<Iterator> mIteratorSource;
			size_t mIndex;
			size_t mDuplicateIndex;

			std::unordered_map<TableAttribute<Iterator> *, CellInfo> mCellInfos;

			TableEntry(const Iterator &iterator, size_t index, size_t duplicateIndex);

			void AddCell(TableAttribute<Iterator> *attribute, std::unique_ptr<Widget> &&cell);
			void RemoveCell(TableAttribute<Iterator> *attribute);

			void HandleCellSizeConstraintsChanged(TableAttribute<Iterator> *attribute);
	};

	template <typename Iterator>
	inline TableEntry<Iterator>::CellInfo::CellInfo
	(
		std::unique_ptr<Widget> &&cell,
		boost::signals2::scoped_connection sizeConstraintsChangedConnection
	) :
		Cell(std::move(cell)),
		SizeConstraintsChangedConnection(std::move(sizeConstraintsChangedConnection))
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
	void TableEntry<Iterator>::AddCell(TableAttribute<Iterator> *attribute, std::unique_ptr<Widget> &&cell)
	{
		Feature<Item>::AddChildUnowned(cell);

		Widget *cellRaw = cell.get();

		mCellInfos.emplace
		(
			std::piecewise_construct,
			std::make_tuple(attribute),
			std::make_tuple
			(
				std::move(cell),
				cellRaw->AddSizeConstraintsChangedHandler
				(
					[this, attribute](auto &&, auto &&) { HandleCellSizeConstraintsChanged(attribute); }
				)
			)
		);
	}

	template <typename Iterator>
	inline void TableEntry<Iterator>::RemoveCell(TableAttribute<Iterator> *attribute)
	{
		if (mCellInfos.count(attribute))
		{
			auto cell = mCellInfos.at(attribute).Widget;

			Feature<Item>::RemoveChild(cell);
			mCellInfos.erase(attribute);
		}
	}

	template <typename Iterator>
	inline void TableEntry<Iterator>::HandleCellSizeConstraintsChanged(TableAttribute<Iterator> *attribute)
	{
		constexpr auto infLength =
			Geometry::Length::from_value(std::numeric_limits<double>::infinity());

		const auto &flow = Widget::GetEffectiveFlow();
		const auto axisP = flow.GetPrimaryAxis();
		const auto axisS = flow.GetSecondaryAxis();
		const auto axisT = flow.GetTertiaryAxis();

		boost::qvm::vec<Geometry::Length, 3> minimumSize = boost::qvm::zero_vec<Geometry::Length, 3>();
		boost::qvm::vec<Geometry::Length, 3> preferredSize = boost::qvm::zero_vec<Geometry::Length, 3>();
		
		for (const auto &attrCellInfoPair : mCellInfos)
		{
			const auto &cell = attrCellInfoPair.second.Cell;
			const auto &cellMinimumSize = cell->GetMinimumSize();
			const auto &cellPreferredSize = cell->GetPreferredSize();
			
			axisP(minimumSize) += axisP(cellMinimumSize);
			axisP(preferredSize) += axisP(preferredSize);
			axisS(minimumSize) = std::max(axisS(minimumSize), axisS(cellMinimumSize));
			axisS(preferredSize) = std::max(axisS(preferredSize), axisS(cellPreferredSize));
			axisT(minimumSize) = std::max(axisT(minimumSize), axisT(cellMinimumSize));
			axisT(preferredSize) = std::max(axisT(preferredSize), axisT(cellPreferredSize));
		}
		
		Widget::SetSizeConstraints(SizeConstraints(minimumSize, preferredSize, { infLength, infLength, infLength }));
		
		mCellSizeConstraintsChanged(attribute);
	}
}

#endif
