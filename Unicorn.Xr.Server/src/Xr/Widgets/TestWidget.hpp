#ifndef Unicorn_Xr_Widgets_TestWidget_hpp
#define Unicorn_Xr_Widgets_TestWidget_hpp

#include <OgreEntity.h>

#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TestWidget :
		public Widget
	{
		public:
			TestWidget();
		protected:
			virtual void UpdateSceneNode() override;
		private:
			Ogre::Entity *mEntity;
			int mPointings;

			void HandleSizeChanged();
			void HandleGestureMade(std::shared_ptr<Gestures::Gesture> gesture);
			void HandleGestureUnmade(std::shared_ptr<Gestures::Gesture> gesture);
			void HandlePointingMade();
			void HandlePointingUnmade();
	};
}
}
}

#endif
