#ifndef Kros_Core_Tasks_ServiceIntent_hpp
#define Kros_Core_Tasks_ServiceIntent_hpp

#include <Kros/Core/Symbolic/Struct.hpp>

#include "Intent.hpp"

namespace Kros::Core
{
	class ServiceIntent
	{
		public:
			static ServiceIntentClass GetBaseClass();

			ServiceIntent(ServiceIntentClass class_, Struct arguments);

			operator Intent() const;

			const ServiceIntentClass& GetClass() const;
			const Struct& GetArguments() const;
		private:
			ServiceIntentClass mClass;
			Struct mArguments;
	};

	inline ServiceIntent::operator Intent() const
	{
		return Intent(mClass, mArguments);
	}
};

#endif
