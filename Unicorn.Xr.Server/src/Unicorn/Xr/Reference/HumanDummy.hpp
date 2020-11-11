#ifndef Unicorn_Xr_Reference_HumanDummy_hpp
#define Unicorn_Xr_Reference_HumanDummy_hpp

#include "Unicorn/Xr/MovableEntity.hpp"

namespace Unicorn::Xr::Reference
{
	/*!
		\brief A movable Entity with a human model for testing purpose.
	*/
	class HumanDummy :
		public MovableEntity
	{
		public:
			HumanDummy();
		private:
			void InitializeOgre();
	};
}

#endif
