#ifndef Kros_Core_detail_TestSession_hpp
#define Kros_Core_detail_TestSession_hpp

#include <map>
#include <memory>
#include <string>

#include "Kros/Core/Session.hpp"
#include "Kros/Core/Tasks/IntentClass.hpp"

namespace Kros::Core::detail
{
	class TestSession :
		public Session
	{
		public:
			TestSession(Intents::ActivateSessionIntent intent);
			virtual ~TestSession() = default;

			void RunCli();
		private:
			std::map<std::string, IntentClass> mIntentClassesByCommands;
	};
};

#endif
