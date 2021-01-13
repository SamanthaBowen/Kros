#ifndef Unicorn_Xr_Widgets_WrapperWidget_hpp
#define Unicorn_Xr_Widgets_WrapperWidget_hpp

#include "Widget.hpp"

namespace Unicorn::Xr::Widgets
{
	/*!
		\brief A Widget that wraps an inner Widget.

		\tparam W The inner Widget type.
	*/
	template <typename W>
	class WrapperWidget :
		public Widget
	{
		public:
			WrapperWidget(Utils::Text::utf8 name, std::unique_ptr<W> innerWidget);

			template <typename... Args>
			WrapperWidget(Utils::Text::utf8 name, Args... innerWidgetArgs);

			virtual ~WrapperWidget() = default;
		protected:
			std::unique_ptr<W> mInnerWidget;
			boost::signals2::scoped_connection mInnerWidgetSizeContraintsChangedConnection;

			virtual void HandleSizeChanged(const boost::qvm::vec<Geometry::Length, 3> &oldSize, const boost::qvm::vec<Geometry::Length, 3> &newSize) override;
	};

	template <typename W>
	WrapperWidget<W>::WrapperWidget(Utils::Text::utf8 name, std::unique_ptr<W> innerWidget) :
		Widget(std::move(name)),
		mInnerWidget(Widget::AddChildUnowned(std::move(innerWidget)))
	{
		mInnerWidgetSizeContraintsChangedConnection =
			mInnerWidget->AddSizeConstraintsChangedHandler([this](auto &&o, auto &&n) { Widget::SetSizeConstraints(n); });

		Widget::SetSizeConstraints(mInnerWidget->GetSizeConstraints());
	}

	template <typename W>
	template <typename... Args>
	WrapperWidget<W>::WrapperWidget(Utils::Text::utf8 name, Args... innerWidgetArgs) :
		WrapperWidget(std::move(name), std::make_unique<W>(std::forward<Args>(innerWidgetArgs)...))
	{
	}

	template <typename W>
	void WrapperWidget<W>::HandleSizeChanged(const boost::qvm::vec<Geometry::Length, 3> &oldSize, const boost::qvm::vec<Geometry::Length, 3> &newSize)
	{
		mInnerWidget->SetSize(newSize);
	}
}

#endif
