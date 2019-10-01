#ifndef Unicorn_Xr_Widgets_Features_TableHeader_hpp
#define Unicorn_Xr_Widgets_Features_TableHeader_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr::Widgets::Features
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
				struct CellInfo
				{
					Widget *Cell;
					boost::signals2::scoped_connection SizeConstraintsChangedConnection;

					CellInfo
					(
						Widget *cell,
						boost::signals2::scoped_connection sizeConstraintsChangedConnection
					);
				};
				
				boost::signals2::signal<void(TableAttribute<Iterator> *)> mCellSizeConstraintsChanged;
				std::unordered_map<const TableAttribute<Iterator> *, CellInfo> mCellInfos;

				TableHeader() = default;

				void AddCell(TableAttribute<Iterator> *attribute, Widget *cell);
				void RemoveCell(const TableAttribute<Iterator> *attribute);
				
				void HandleCellSizeConstraintsChanged(TableAttribute<Iterator> *attribute);
		};

		template <typename Iterator>
		inline TableHeader<Iterator>::CellInfo::CellInfo(Widget *cell, boost::signals2::scoped_connection sizeConstraintsChangedConnection) :
			Cell(cell),
			SizeConstraintsChangedConnection(std::move(sizeConstraintsChangedConnection))
		{
		}
		
		template <typename Iterator>
		inline void TableHeader<Iterator>::AddCell(TableAttribute<Iterator> *attribute, Widget *cell)
		{
			Widget::AddChild(cell);
			mCellInfos.emplace
			(
				std::piecewise_construct,
				std::make_tuple(attribute),
				std::make_tuple
				(
					cell,
					cell->AddSizeConstraintsChangedHandler
					(
						[this, attribute](auto &&o, auto &&n){ HandleCellSizeConstraintsChanged(attribute); }
					)
				)
			);
		}

		template <typename Iterator>
		inline void TableHeader<Iterator>::RemoveCell(const TableAttribute<Iterator> *attribute)
		{
			if (mCellInfos.count(attribute))
			{
				auto cell = mCellInfos.at(attribute).Cell;

				mCellInfos.erase(attribute);
				Widget::RemoveChild(cell);
			}
		}

		template <typename Iterator>
		inline void TableHeader<Iterator>::HandleCellSizeConstraintsChanged(TableAttribute<Iterator> *attribute)
		{
			constexpr auto infLength =
				Geometry::Length::from_value(std::numeric_limits<double>::infinity());

			const auto &flow = Widget::GetLayoutFlow();

			boost::qvm::vec<Geometry::Length, 3> minimumSize = boost::qvm::zero_vec<Geometry::Length, 3>();
			boost::qvm::vec<Geometry::Length, 3> preferredSize = boost::qvm::zero_vec<Geometry::Length, 3>();
			
			for (const auto &attrCellInfoPair : mCellInfos)
			{
				const auto &cell = attrCellInfoPair.second.Cell;
				const auto &cellMinimumSize = cell->GetMinimumSize();
				const auto &cellPreferredSize = cell->GetPreferredSize();
				
				flow.Ps(minimumSize) += flow.Ps(cellMinimumSize);
				flow.Ps(preferredSize) += flow.Ps(preferredSize);
				flow.Ss(minimumSize) = std::max(flow.Ss(minimumSize), flow.Ss(cellMinimumSize));
				flow.Ss(preferredSize) = std::max(flow.Ss(preferredSize), flow.Ss(cellPreferredSize));
				flow.Ts(minimumSize) = std::max(flow.Ts(minimumSize), flow.Ts(cellMinimumSize));
				flow.Ts(preferredSize) = std::max(flow.Ts(preferredSize), flow.Ts(cellPreferredSize));
			}
			
			Widget::SetSizeConstraints(SizeConstraints(minimumSize, preferredSize, { infLength, infLength, infLength }));
			
			mCellSizeConstraintsChanged(attribute);
		}
	}
}

#endif
