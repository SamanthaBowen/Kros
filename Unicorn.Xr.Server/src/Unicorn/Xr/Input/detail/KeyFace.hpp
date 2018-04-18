#ifndef Unicorn_Xr_Input_detail_KeyFace
#define Unicorn_Xr_Input_detail_KeyFace

#include <optional>

#include "Unicorn/Xr/Widgets/Widget.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Input
{
namespace detail
{
	class Key;

	class KeyFace :
		public Widgets::Widget
	{
		friend class detail::Key;

		public:
			virtual ~KeyFace() = default;
		private:
			std::shared_ptr<Widgets::Features::Label> mLabel0;
			std::shared_ptr<Widgets::Features::Label> mLabel1;
			std::shared_ptr<Widgets::Features::Label> mLabel2;
			std::shared_ptr<Widgets::Features::Label> mLabel3;

			KeyFace();

			void SetLabelValues
			(
				std::optional<Utils::Text::utf8> lv0,
				std::optional<Utils::Text::utf8> lv1,
				std::optional<Utils::Text::utf8> lv2,
				std::optional<Utils::Text::utf8> lv3
			);

			virtual void HandleThemeChanged() override;
			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;

			virtual void HandleSizeChanged
			(
				const boost::qvm::vec<double, 3> &oldSize,
				const boost::qvm::vec<double, 3> &newSize
			) override;

			void UpdateLabelValue
			(
				std::shared_ptr<Widgets::Features::Label> &label,
				std::optional<Utils::Text::utf8> value
			);

			void UpdateLabelArrangement();
	};
}
}
}
}

#endif
