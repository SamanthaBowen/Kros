#ifndef Unicorn_Xr_Widgets_Features_TableAttribute_hpp
#define Unicorn_Xr_Widgets_Features_TableAttribute_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Feature.hpp"
#include "Label.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	template <typename Collection>
	class Table;

	template <typename Iterator>
	class TableAttribute :
		public Widget
	{
		template <typename>
		friend class Features::Table;

		private:
			size_t mIndex;

			// TODO: Should TableAttribute inherit Feature<Attribute>?
			std::unique_ptr<Widget> mHeader;

			// TODO: `Iterator->Widget!` or `TableEntry->Widget!`?
			std::function<std::unique_ptr<Widget>(const Iterator &)> mWidgetFactory;

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(std::unique_ptr<Widget> &&header, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;

			void SetSizeConstraints(const SizeConstraints &sizeConstraints);
	};

	template <typename Iterator>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<Iterator>::TableAttribute(std::unique_ptr<Widget> &&header, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory) :
		Widget(std::to_string(uint64_t(this))),
		mHeader(std::move(header)),
		mWidgetFactory
		(
			[sf { std::move(sourceFactory) }, ff { std::move(featureFactory) }](const Iterator &iter)
			{
				return ff(sf(iter));
			}
		)
	{
	}

	template <typename Iterator>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<Iterator>::TableAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory) :
		TableAttribute
		(
			std::make_unique<Label>(std::to_string(uint64_t(this) + 1), name),
			std::forward<SourceFactory>(sourceFactory), std::forward<FeatureFactory>(featureFactory)
		)
	{
	}

	template <typename Iterator>
	void TableAttribute<Iterator>::HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize)
	{
		// TODO: Resize cells.
	}

	template <typename Iterator>
	void TableAttribute<Iterator>::SetSizeConstraints(const SizeConstraints &sizeConstraints)
	{
		Widget::SetSizeConstraints(sizeConstraints);
	}
}

#endif
