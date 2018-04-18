#ifndef Unicorn_Xr_Input_detail_Key
#define Unicorn_Xr_Input_detail_Key

#include "KeyFace.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"
#include "Unicorn/Xr/Widgets/Features/HoldButton.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Input
{
namespace detail
{
	class Key :
		public Widgets::Widget
	{
		public:
			Key
			(
				std::optional<Utils::Text::utf8> lv0,
				std::optional<Utils::Text::utf8> lv1,
				std::optional<Utils::Text::utf8> lv2,
				std::optional<Utils::Text::utf8> lv3
			);

			//virtual ~Key() = default;
		private:
			std::shared_ptr<KeyFace> mFace;
			std::shared_ptr<Widgets::Features::HoldButton> mInner;

			virtual void HandleSizeChanged
			(
				const boost::qvm::vec<double, 3> &oldSize,
				const boost::qvm::vec<double, 3> &newSize
			) override;
	};
}
}
}
}

#endif
