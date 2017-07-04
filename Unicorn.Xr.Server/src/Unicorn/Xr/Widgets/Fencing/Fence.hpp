#ifndef Unicorn_Xr_Widgets_Fencing_Fence_hpp
#define Unicorn_Xr_Widgets_Fencing_Fence_hpp

#include <boost/optional.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Fencing
{
	class Fence :
		public Widget
	{
		public:
			virtual void SetHighlighted(bool highlighted) = 0;

			virtual boost::optional<boost::qvm::vec<bool, 3>> GetCornerInfo(const std::shared_ptr<Entity> &corner) const = 0;

			template <typename Func>
			boost::signals2::connection AddPieceGrabChangedHandler(Func &&func) { return mPieceGrabChanged.connect(func); }
		protected:
			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab> grab, bool grabbed)> mPieceGrabChanged;

			Fence(const Utils::Text::utf8 &name) :
				Widget(name)
			{
			}
	};
}
}
}
}

#endif
