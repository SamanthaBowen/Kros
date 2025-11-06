#ifndef Kros_Core_Tasks_Service_hpp
#define Kros_Core_Tasks_Service_hpp

#include "Task.hpp"
#include "ServiceIntent.hpp"

namespace Kros::Core
{
	class Service :
		public Task
	{
		public:
			using direct_bases = std::tuple<Task>;

			using Class = ServiceClass;
			using Intent = ServiceIntent;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Service(ServiceIntent intent);

			// TODO: ServiceClass GetClass() const;
			ServiceIntent GetIntent() const;
		private:
			ServiceIntent mIntent;

			virtual Core::Intent GetIntentImpl() const override;
	};
};

#endif
