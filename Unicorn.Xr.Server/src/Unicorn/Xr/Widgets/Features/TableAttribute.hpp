#ifndef Unicorn_Xr_Widgets_Features_TableAttribute_hpp
#define Unicorn_Xr_Widgets_Features_TableAttribute_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Feature.hpp"
#include "Label.hpp"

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
	class TableAttribute :
		public Widget
	{
		template <typename, typename>
		friend class Table;

		private:
			size_t mIndex;

			// TODO: Should TableAttribute inherit Feature<Attribute>?
			std::shared_ptr<Widget> mHeader;
			std::function<std::shared_ptr<Widget>(const TItem &)> mWidgetFactory;

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(const std::shared_ptr<Widget> &header, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);
	};

	template <typename TItem>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<TItem>::TableAttribute(const std::shared_ptr<Widget> &header, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory) :
		Widget(std::to_string(uint64_t(this))),
		mHeader(header),
		mWidgetFactory
		(
			[sf { std::move(sourceFactory) }, ff { std::move(featureFactory) }](const TItem &item)
			{
				return ff(sf(item));
			}
		)
	{
	}

	template <typename TItem>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<TItem>::TableAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory) :
		TableAttribute(yield_shared(new Label(std::to_string(uint64_t(this) + 1), name)), std::forward<SourceFactory>(sourceFactory), std::forward<FeatureFactory>(featureFactory))
	{
	}
}
}
}
}

#endif
