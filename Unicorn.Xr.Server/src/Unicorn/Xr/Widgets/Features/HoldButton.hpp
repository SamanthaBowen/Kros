#ifndef Unicorn_Xr_Widgets_Features_HoldButton_hpp
#define Unicorn_Xr_Widgets_Features_HoldButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	class HoldButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			HoldButton();
			HoldButton(const Utils::Text::utf8 &name);
			HoldButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<bool>> &source);

			template <typename U>
			HoldButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
				HoldButton(name, std::make_shared<Sources::AdapterSource<bool>>(source))
			{
			}

			virtual ~HoldButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);
			
			Geometry::Length GetMaxTravel() const;
			void SetMaxTravel(Geometry::Length maxTravel);
		private:
			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			virtual void HandleThemeChanged() override;
	};
	
	inline Geometry::Length HoldButton::GetMaxTravel() const
	{
		return mInnerWidget->GetMaxTravel();
	}
	
	inline void HoldButton::SetMaxTravel(Geometry::Length maxTravel)
	{
		mInnerWidget->SetMaxTravel(maxTravel);
	}
}

#endif
