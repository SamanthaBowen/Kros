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
			WrapperFeature(const Utils::Text::utf8 &name, std::shared_ptr<W> innerWidget);

			template <typename... Args>
			WrapperFeature(const Utils::Text::utf8 &name, Args... innerWidgetArgs);

			virtual ~WrapperFeature() = default;
		protected:
			std::shared_ptr<W> mInnerWidget;

			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
	};

	template <typename T, typename W>
	WrapperFeature<T, W>::WrapperFeature(const Utils::Text::utf8 &name, std::shared_ptr<W> innerWidget) :
		Feature<T>(name),
		mInnerWidget(AddChild(innerWidget))
	{
		mInnerWidget->AddMinimumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetMinimumSize(n); });
		mInnerWidget->AddPreferredSizeChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetPreferredSize(n); });
		mInnerWidget->AddMaximumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetMaximumSize(n); });
	}

	template <typename T, typename W>
	template <typename... Args>
	WrapperFeature<T, W>::WrapperFeature(const Utils::Text::utf8 &name, Args... innerWidgetArgs) :
		WrapperFeature(name, yield_shared(new W(std::forward<Args>(innerWidgetArgs)...)))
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
