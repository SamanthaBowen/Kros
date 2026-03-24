/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Widgets_Features_WrapperFeature_hpp
#define Kros_XrUi_Widgets_Features_WrapperFeature_hpp

#include "Feature.hpp"

namespace Kros::XrUi::Widgets::Features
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
			boost::signals2::scoped_connection mSizeChangedConnection;
			boost::signals2::scoped_connection mInnerWidgetSizeContraintsChangedConnection;
	};

	template <typename T, typename W>
	WrapperFeature<T, W>::WrapperFeature(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<T>> source, std::unique_ptr<W> &&innerWidget) :
		Feature<T>(std::move(name), std::move(source)),
		mInnerWidget(Feature<T>::AddChildUnowned(std::move(innerWidget)))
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
			Feature<T>::AddSizeChangedHandler([this] (const auto &o, const auto &n) { Feature<T>::SetArrangementSize(mInnerWidget.get(), n); });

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
}

#endif
