#ifndef Unicorn_Xr_Widgets_Features_WrapperFeature_hpp
#define Unicorn_Xr_Widgets_Features_WrapperFeature_hpp

#include "Feature.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	/*!
		\brief A feature that conveniently wraps a single Widget.
	*/
	template <typename T, typename W>
	class WrapperFeature :
		public Feature<T>
	{
		public:
			WrapperFeature(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<T>> &source, std::shared_ptr<W> innerWidget);

			template <typename... Args>
			WrapperFeature(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<T>> &source, Args... innerWidgetArgs);

			virtual ~WrapperFeature() = default;
		protected:
			std::shared_ptr<W> mInnerWidget;

			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
	};

	template <typename T, typename W>
	WrapperFeature<T, W>::WrapperFeature(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<T>> &source, std::shared_ptr<W> innerWidget) :
		Feature<T>(name, source),
		mInnerWidget(Feature<T>::AddChild(innerWidget))
	{
		Feature<T>::SetSizeSpecs(mInnerWidget->GetSizeSpecs());
		mInnerWidget->AddSizeSpecsChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetSizeSpecs(n); });
	}

	template <typename T, typename W>
	template <typename... Args>
	WrapperFeature<T, W>::WrapperFeature(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<T>> &source, Args... innerWidgetArgs) :
		WrapperFeature(name, source, yield_shared(new W(std::forward<Args>(innerWidgetArgs)...)))
	{
	}

	template <typename T, typename W>
	void WrapperFeature<T, W>::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
	{
		mInnerWidget->SetSize(newSize);
	}
}
}
}
}

#endif
