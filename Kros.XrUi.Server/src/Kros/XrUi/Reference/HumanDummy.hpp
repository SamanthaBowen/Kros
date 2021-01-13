#ifndef Kros_XrUi_Reference_HumanDummy_hpp
#define Kros_XrUi_Reference_HumanDummy_hpp

#include "Kros/XrUi/MovableEntity.hpp"

namespace Kros::XrUi::Reference
{
	//! \brief A movable Entity with a human model for testing purpose.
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
