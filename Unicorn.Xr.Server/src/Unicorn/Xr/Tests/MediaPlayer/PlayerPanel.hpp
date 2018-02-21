#ifndef Unicorn_Xr_Tests_MediaPlayer_PlayerPanel_hpp
#define Unicorn_Xr_Tests_MediaPlayer_PlayerPanel_hpp

#include "Player.hpp"

#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"
#include "Unicorn/Xr/Widgets/Features/Feature.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Tests
{
namespace MediaPlayer
{
	class PlayerPanel :
		public Widgets::Features::Feature<std::shared_ptr<Player>>
	{
		public:
			PlayerPanel();
		private:
			std::shared_ptr<Widgets::Containers::LinearPanel> mPanel;

			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
	};
}
}
}
}

#endif
