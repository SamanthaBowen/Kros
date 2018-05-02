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
				std::optional<Utils::Text::utf8> lv0 = std::nullopt,
				std::optional<Utils::Text::utf8> lv1 = std::nullopt,
				std::optional<Utils::Text::utf8> lv2 = std::nullopt,
				std::optional<Utils::Text::utf8> lv3 = std::nullopt,
				double heightRatio = 1,
				double widthRatio = 1
			);

			bool GetIsPressed() const;

			template <typename H>
			boost::signals2::connection AddIsPressedChangedHandler(H &&handler)
			{
				return
					mInner->AddValueChangedHandler
					(
						[ h { std::forward<H>(handler) } ]
						(auto &&o, auto &&n)
						{
							h(*o, *n);
						}
					);
			}
		private:
			std::shared_ptr<KeyFace> mFace;
			std::shared_ptr<Widgets::Features::HoldButton> mInner;

			virtual void HandleSizeChanged
			(
				const boost::qvm::vec<double, 3> &oldSize,
				const boost::qvm::vec<double, 3> &newSize
			) override;
	};

	inline bool Key::GetIsPressed() const
	{
		return mInner->GetValue();
	}
}
}
}
}

#endif
