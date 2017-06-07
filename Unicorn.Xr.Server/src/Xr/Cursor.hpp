#ifndef Unicorn_Xr_Cursor_hpp
#define Unicorn_Xr_Cursor_hpp

#include "Entity.hpp"

namespace Unicorn
{
	namespace Xr
	{
		class Cursor :
			public Entity
		{
			protected:
				virtual void UpdateSceneNode() override;
		};
	}
}

#endif
