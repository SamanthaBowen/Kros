#ifndef Kros_XrUi_Widgets_WrapperWidget_hpp
#define Kros_XrUi_Widgets_WrapperWidget_hpp

#include "Widget.hpp"

namespace Kros::XrUi::Widgets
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
			boost::signals2::scoped_connection mSizeChangedConnection;
			boost::signals2::scoped_connection mInnerWidgetSizeContraintsChangedConnection;
	};

	template <typename W>
	WrapperWidget<W>::WrapperWidget(Utils::Text::utf8 name, std::unique_ptr<W> innerWidget) :
		Widget(std::move(name)),
		mInnerWidget(Widget::AddChildUnowned(std::move(innerWidget)))
	{
		mInnerWidget->SetSpecifiedStyle
		(
			Styling::StyleBlock
			{
				Styling::ColorStyleSpec::Inherit,
				Styling::ModelStyleSpec::Inherit,
				Styling::TextStyleSpec::Inherit,
				Styling::ButtonStyleSpec::Inherit,
				// TODO: Use inherit style on inner widget.
				Styling::LayoutStyleSpec
				{
					Styling::SizeLengthContainerRatio(1),	// Size
					false,									// Resizability
					Geometry::Length::from_value(0),		// Margin
					Geometry::Length::from_value(0),		// Padding
					Styling::FramingSpec::None,				// Framing
				}
			}
		);

		mSizeChangedConnection =
			Widget::AddSizeChangedHandler([this] (const auto &o, const auto &n) { Widget::SetArrangementSize(mInnerWidget.get(), n); });

		mInnerWidgetSizeContraintsChangedConnection =
			mInnerWidget->AddSizeConstraintsChangedHandler([this] (const auto &o, const auto &n) { SetSizeConstraints(n); });

		Widget::SetSizeConstraints(mInnerWidget->GetSizeConstraints());
	}

	template <typename W>
	template <typename... Args>
	inline WrapperWidget<W>::WrapperWidget(Utils::Text::utf8 name, Args... innerWidgetArgs) :
		WrapperWidget(std::move(name), std::make_unique<W>(std::forward<Args>(innerWidgetArgs)...))
	{
	}
}

#endif
