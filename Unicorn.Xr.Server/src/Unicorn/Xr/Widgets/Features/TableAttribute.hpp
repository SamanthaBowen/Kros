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
			std::shared_ptr<Widget> mHeader;

			// TODO: `Iterator->Widget!` or `TableEntry->Widget!`?
			std::function<std::shared_ptr<Widget>(const Iterator &)> mWidgetFactory;

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(const std::shared_ptr<Widget> &header, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;

			void SetSizeSpecs(const SizeSpecs &sizeSpecs);
	};

	template <typename Iterator>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<Iterator>::TableAttribute(const std::shared_ptr<Widget> &header, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory) :
		Widget(std::to_string(uint64_t(this))),
		mHeader(header),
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
		TableAttribute(yield_shared(new Label(std::to_string(uint64_t(this) + 1), name)), std::forward<SourceFactory>(sourceFactory), std::forward<FeatureFactory>(featureFactory))
	{
	}

	template <typename Iterator>
	void TableAttribute<Iterator>::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
	{
		// TODO: Resize cells.
	}

	template <typename Iterator>
	void TableAttribute<Iterator>::SetSizeSpecs(const SizeSpecs &sizeSpecs)
	{
		Widget::SetSizeSpecs(sizeSpecs);
	}
}
}
}
}

#endif
