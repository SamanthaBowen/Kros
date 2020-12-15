#ifndef Unicorn_Xr_Widgets_Features_WrapperFeature_hpp
#define Unicorn_Xr_Widgets_Features_WrapperFeature_hpp

#include "Feature.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	/*!
		\brief A Feature that conveniently wraps a single Widget.

		\tparam T The Feature value type.
		\tparam W The inner Widget type.
	*/
	template <typename T, typename W>
	class WrapperFeature :
		public Feature<T>
	{
		public:
			WrapperFeature(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<T>> source, std::unique_ptr<W> &&innerWidget);

			template <typename... Args>
			WrapperFeature(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<T>> source, Args... innerWidgetArgs);

			virtual ~WrapperFeature() = default;
		protected:
			std::unique_ptr<W> mInnerWidget;
			boost::signals2::scoped_connection mStyleEffectiveChangedConnection;
			boost::signals2::scoped_connection mInnerWidgetSizeContraintsChangedConnection;

			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
	};

	template <typename T, typename W>
	WrapperFeature<T, W>::WrapperFeature(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<T>> source, std::unique_ptr<W> &&innerWidget) :
		Feature<T>(std::move(name), std::move(source)),
		mInnerWidget(Feature<T>::AddChildUnowned(std::move(innerWidget)))
	{
		mStyleEffectiveChangedConnection =
			this->AddEffectiveStyleChangedHandler
			(
				[this](const auto &o, const auto &newStyle)
				{
					mInnerWidget->SetSpecifiedStyle
					(
						Styling::StyleBlock
						{
							Styling::ColorStyleSpec(newStyle.Colors),
							Styling::ModelStyleSpec(newStyle.Model),
							Styling::TextStyleSpec(newStyle.Texts),
							Styling::ButtonStyleSpec(newStyle.Buttons)
						}
					);
				}
			);

		mInnerWidgetSizeContraintsChangedConnection =
			mInnerWidget->AddSizeConstraintsChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetSizeConstraints(n); });

		Feature<T>::SetSizeConstraints(mInnerWidget->GetSizeConstraints());
	}

	template <typename T, typename W>
	template <typename... Args>
	WrapperFeature<T, W>::WrapperFeature(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<T>> source, Args... innerWidgetArgs) :
		WrapperFeature
		(
			std::move(name), std::move(source), std::make_unique<W>(std::forward<Args>(innerWidgetArgs)...)
		)
	{
	}

	template <typename T, typename W>
	void WrapperFeature<T, W>::HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize)
	{
		mInnerWidget->SetSize(newSize);
	}
}

#endif
