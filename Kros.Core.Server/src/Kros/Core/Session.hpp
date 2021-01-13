// This pre-guard include avoids compile errors.
#include "Activity.hpp"

#ifndef Kros_Core_Session_hpp
#define Kros_Core_Session_hpp

#include <memory>

namespace Kros
{
namespace Core
{
	class System;

	class Session :
		public Activity
	{
		friend class Core::System;

		public:
			static std::shared_ptr<Session> GetCurrent();

			virtual ~Session() = default;

			virtual std::shared_ptr<Session> GetSession() override final;
		private:
			// TODO: std::unordered_set<std::shared_ptr<Application>> mForkedApplications;

			Session(std::unordered_set<std::shared_ptr<Runtime>> &&runtimes);

			virtual std::shared_ptr<Module> GetModule(const Utils::Id &id) override final;
	};

	inline std::shared_ptr<Session> Session::GetCurrent()
	{
		return Context::GetCurrent()->GetSession();
	}
}
}

#endif
