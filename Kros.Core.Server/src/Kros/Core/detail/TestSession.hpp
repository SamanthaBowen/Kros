#ifndef Kros_Core_detail_TestSession_hpp
#define Kros_Core_detail_TestSession_hpp

#include <memory>

#include "Kros/Core/Session.hpp"

namespace Kros::Core::detail
{
	class TestSession :
		public Session
	{
		public:
			TestSession(Intents::ActivateSessionIntent intent);
			virtual ~TestSession() = default;

			void RunConsole();
	};
};

#endif
