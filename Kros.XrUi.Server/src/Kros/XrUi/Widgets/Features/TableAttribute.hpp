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

#ifndef Kros_XrUi_Widgets_Features_TableAttribute_hpp
#define Kros_XrUi_Widgets_Features_TableAttribute_hpp

#include "TableEntry.hpp"
#include "detail/TableAttributeImpl.hpp"

namespace Kros::XrUi::Widgets::Features
{
	template <typename Collection>
	class Table;

	// TODO: Should TableAttribute inherit Feature<Attribute>?

	template <typename Iterator>
	class TableAttribute :
		public detail::TableAttributeImpl
	{
		template <typename>
		friend class Features::Table;

		private:
			std::function<std::unique_ptr<Widget>(const Iterator&)> mWidgetFactory;

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(Utils::Text::utf8 name, SourceFactory&& sourceFactory, FeatureFactory&& featureFactory);

			std::unique_ptr<Widget> CreateCell(TableEntry<Iterator>* entry);
	};

	template <typename Iterator>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<Iterator>::TableAttribute(Utils::Text::utf8 name, SourceFactory&& sourceFactory, FeatureFactory&& featureFactory) :
		detail::TableAttributeImpl(std::move(name)),
		mWidgetFactory
		(
			[sf { std::move(sourceFactory) }, ff { std::move(featureFactory) }](const Iterator& iter)
			{
				return ff(sf(iter));
			}
		)
	{
	}

	template <typename Iterator>
	std::unique_ptr<Widget> TableAttribute<Iterator>::CreateCell(TableEntry<Iterator>* entry)
	{
		if (const auto iter = entry->GetSource()->TryGetValue())
			return mWidgetFactory(*iter);
		else
			return nullptr;
	}
}

#endif
