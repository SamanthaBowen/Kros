#ifndef Unicorn_Xr_Widgets_Features_HoldButton_hpp
#define Unicorn_Xr_Widgets_Features_HoldButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	class HoldButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			HoldButton();
			HoldButton(Utils::Text::utf8 name);
			HoldButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);

			virtual ~HoldButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);
			
			std::shared_ptr<Sources::Source<Geometry::Length>> GetTravelSource() const;
			void SetTravelSource(std::shared_ptr<Sources::Source<Geometry::Length>> source);
			void ResetTravelSource();
			Geometry::Length GetTravel() const;
			void SetTravel(Geometry::Length travel);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::shared_ptr<Sources::Source<Geometry::Length>> CreateDefaultTravelSource();

			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			Sources::WrapperSource<Geometry::Length> mTravelSource;
			boost::signals2::scoped_connection mTravelChangedConnection;
	};
}

#endif
