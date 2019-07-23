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
			
			std::shared_ptr<Sources::Source<Geometry::Length>> GetMaxTravelSource() const;
			void SetMaxTravelSource(std::shared_ptr<Sources::Source<Geometry::Length>> source);
			void ResetMaxTravelSource();
			Geometry::Length GetMaxTravel() const;
			void SetMaxTravel(Geometry::Length maxTravel);
		private:
			std::shared_ptr<Sources::Source<Geometry::Length>> CreateDefaultMaxTravelSource();

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			Sources::WrapperSource<Geometry::Length> mMaxTravelSource;
			boost::signals2::scoped_connection mMaxTravelChangedConnection;
	};
}

#endif
