#ifndef Unicorn_Xr_Widgets_Features_TableAttribute_hpp
#define Unicorn_Xr_Widgets_Features_TableAttribute_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Feature.hpp"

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
	class TableAttribute
	{
		template <typename, typename>
		friend class Table;

		private:
			// TODO: TableAttribute should inherit Feature<Attribute> to allow for pictures and text in header.
			Utils::Text::utf8 mName;

			std::function<Widget(const TItem &)> mWidgetFactory;

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);
	};

	template <typename TItem>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<TItem>::TableAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory) :
		mName(name),
		mWidgetFactory
		(
			[sf { std::move(sourceFactory) }, ff { std::move(featureFactory) }](const TItem &item)
			{
				return ff(sf(item));
			}
		)
	{
	}
}
}
}
}

#endif
