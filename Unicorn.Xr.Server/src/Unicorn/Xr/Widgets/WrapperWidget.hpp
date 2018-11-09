#ifndef Unicorn_Xr_Widgets_WrapperWidget_hpp
#define Unicorn_Xr_Widgets_WrapperWidget_hpp

#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	template <typename W>
	class WrapperWidget :
		public Widget
	{
		public:
			WrapperWidget(const Utils::Text::utf8 &name, std::shared_ptr<W> innerWidget);

			template <typename... Args>
			WrapperWidget(const Utils::Text::utf8 &name, Args... innerWidgetArgs);

			virtual ~WrapperWidget() = default;
		protected:
			std::shared_ptr<W> mInnerWidget;

			virtual void HandleSizeChanged(const boost::qvm::vec<Geometry::Length, 3> &oldSize, const boost::qvm::vec<Geometry::Length, 3> &newSize) override;
	};

	template <typename W>
	WrapperWidget<W>::WrapperWidget(const Utils::Text::utf8 &name, std::shared_ptr<W> innerWidget) :
		Widget(name),
		mInnerWidget(Widget::AddChild(innerWidget))
	{
		Widget::SetSizeSpecs(mInnerWidget->GetSizeSpecs());
		mInnerWidget->AddSizeSpecsChangedHandler([this](auto &&o, auto &&n) { Widget::SetSizeSpecs(n); });
	}

	template <typename W>
	template <typename... Args>
	WrapperWidget<W>::WrapperWidget(const Utils::Text::utf8 &name, Args... innerWidgetArgs) :
		WrapperWidget(name, std::make_shared<W>(std::forward<Args>(innerWidgetArgs)...))
	{
	}

	template <typename W>
	void WrapperWidget<W>::HandleSizeChanged(const boost::qvm::vec<Geometry::Length, 3> &oldSize, const boost::qvm::vec<Geometry::Length, 3> &newSize)
	{
		mInnerWidget->SetSize(newSize);
	}
}
}
}

#endif
