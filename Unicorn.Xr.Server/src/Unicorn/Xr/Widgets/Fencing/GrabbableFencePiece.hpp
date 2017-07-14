#ifndef Unicorn_Xr_Widgets_Fencing_GrabbableFencePiece_hpp
#define Unicorn_Xr_Widgets_Fencing_GrabbableFencePiece_hpp

#include "FencePiece.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Fencing
{
	class GrabbableFencePiece :
		public FencePiece
	{
		public:
			GrabbableFencePiece(const Utils::Text::utf8 &name);

			virtual bool GetGrabTargetable() const override;

			template <typename Func>
			boost::signals2::connection AddGrabChangedHandler(Func &&func) { return mGrabChangedHandler.connect(func); }
		protected:
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
		private:
			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab>, bool grabbed)> mGrabChangedHandler;
	};
}
}
}
}

#endif
