#ifndef Kros_Aux_Editing_Delta_hpp
#define Kros_Aux_Editing_Delta_hpp

#include <memory>

namespace Kros::Aux::Editing
{
	class Command;

	class Delta
	{
		public:
			virtual ~Delta() = default;

			virtual void Apply() = 0;
			virtual void Unapply() = 0;
	};
}

#endif
