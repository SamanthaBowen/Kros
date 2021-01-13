#ifndef Kros_XrUi_Input_detail_KeyFace
#define Kros_XrUi_Input_detail_KeyFace

#include <optional>
#include <boost/signals2/connection.hpp>

#include "Kros/XrUi/Widgets/Widget.hpp"
#include "Kros/XrUi/Widgets/Features/Label.hpp"

namespace Kros::XrUi::Input::detail
{
	class KeyButton;

	class KeyFace :
		public Widgets::Widget
	{
		friend class detail::KeyButton;

		public:
			virtual ~KeyFace() = default;
		private:
			std::unique_ptr<Widgets::Features::Label> mLabel0;
			std::unique_ptr<Widgets::Features::Label> mLabel1;
			std::unique_ptr<Widgets::Features::Label> mLabel2;
			std::unique_ptr<Widgets::Features::Label> mLabel3;

			boost::signals2::scoped_connection mLabel0SizeChangedConnection;
			boost::signals2::scoped_connection mLabel1SizeChangedConnection;
			boost::signals2::scoped_connection mLabel2SizeChangedConnection;
			boost::signals2::scoped_connection mLabel3SizeChangedConnection;

			KeyFace();

			void SetLabelValues
			(
				std::optional<Utils::Text::utf8> lv0,
				std::optional<Utils::Text::utf8> lv1,
				std::optional<Utils::Text::utf8> lv2,
				std::optional<Utils::Text::utf8> lv3
			);

			virtual void HandleThemeChanged() override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			virtual void HandleSizeChanged
			(
				const Geometry::Size &oldSize, const Geometry::Size &newSize
			) override;

			void UpdateLabelValue
			(
				std::unique_ptr<Widgets::Features::Label> &label,
				boost::signals2::scoped_connection &labelSizeChangedConnection,
				std::optional<Utils::Text::utf8> value
			);

			void UpdateLabelArrangement();
	};
}

#endif
