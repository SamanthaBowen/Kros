#ifndef Kros_Core_Tasks_Activity_hpp
#define Kros_Core_Tasks_Activity_hpp

#include "Task.hpp"
#include "ActivityIntent.hpp"

namespace Kros::Core
{
	class Session;

	class Activity :
		public Task
	{
		public:
			using direct_bases = std::tuple<Task>;

			using Class = ActivityClass;
			using Intent = ActivityIntent;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Activity(ActivityIntent intent);

			// TODO: ActivityClass GetClass() const;
			std::shared_ptr<Session> GetSession() const;
			ActivityIntent GetIntent() const;
		private:
			std::shared_ptr<Session> mSession;
			ActivityIntent mIntent;

			virtual Core::Intent GetIntentImpl() const override;
	};
};

#include "Kros/Core/Session.hpp"

#endif
