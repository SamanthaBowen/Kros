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
}

#endif
