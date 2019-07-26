#ifndef Unicorn_Xr_Input_detail_KeyButton
#define Unicorn_Xr_Input_detail_KeyButton

#include "KeyFace.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"
#include "Unicorn/Xr/Widgets/Features/HoldButton.hpp"

namespace Unicorn::Xr::Input::detail
{
	class KeyButton :
		public Widgets::Widget
	{
		public:
			KeyButton
			(
				std::optional<Utils::Text::utf8> lv0 = std::nullopt,
				std::optional<Utils::Text::utf8> lv1 = std::nullopt,
				std::optional<Utils::Text::utf8> lv2 = std::nullopt,
				std::optional<Utils::Text::utf8> lv3 = std::nullopt,
				double heightRatio = 1,
				double widthRatio = 1
			);

			bool GetIsPressed() const;
			std::shared_ptr<Sources::Source<bool>> GetIsPressedSource();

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
			std::unique_ptr<KeyFace> mFace;
			std::unique_ptr<Widgets::Features::HoldButton> mInner;

			virtual void HandleSizeChanged
			(
				const Geometry::Size &oldSize,
				const Geometry::Size &newSize
			) override;
	};

	inline bool KeyButton::GetIsPressed() const
	{
		return mInner->GetValue();
	}

	inline std::shared_ptr<Sources::Source<bool>> KeyButton::GetIsPressedSource()
	{
		return mInner->GetSource();
	}
}

#endif
