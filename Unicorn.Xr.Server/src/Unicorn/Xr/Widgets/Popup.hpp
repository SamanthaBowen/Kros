#ifndef Unicorn_Xr_Widgets_Popup_hpp
#define Unicorn_Xr_Widgets_Popup_hpp

#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Containers/FilledContainer.hpp"

namespace Unicorn::Xr::Widgets
{
	class PopupButton;

	//! \brief A FilledContainer that is opend and closed by a PopupButton.
	class Popup :
		public Containers::FilledContainer
	{
		friend PopupButton;

		public:
			virtual ~Popup() = default;
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			PopupButton *mButton;
			boost::signals2::scoped_connection mButtonEffectiveStyleChangedConnection;
			boost::signals2::scoped_connection mButtonRelativePoseChanged;

			Popup(PopupButton *button);

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldEffectiveStyle, const Styling::Style &newEffectiveStyle) override;

			void UpdatePose();
	};
}

#endif
