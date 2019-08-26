#ifndef Unicorn_Xr_Widgets_Fencing_FencePiece_hpp
#define Unicorn_Xr_Widgets_Fencing_FencePiece_hpp

#include <memory>
#include <string>

#include "../Widget.hpp"

namespace Unicorn::Xr::Widgets::Fencing
{
	class FencePiece :
		public Widget
	{
		public:
			FencePiece();
			FencePiece(const Utils::Text::utf8 &name);

			template <typename Func>
			boost::signals2::connection AddIsBeingTouchedChangedHandler(Func &&func) { return mIsTouchedChanged.connect(func); }
		protected:
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) override;
		private:
			boost::signals2::signal<void(bool oldIsTouched, bool newIsTouched)> mIsTouchedChanged;
	};
}

#endif
