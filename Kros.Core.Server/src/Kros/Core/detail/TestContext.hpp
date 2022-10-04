#ifndef Kros_Core_detail_TestContext_hpp
#define Kros_Core_detail_TestContext_hpp

#include <memory>

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"

namespace Kros::Core::detail
{
	class TestContext :
		public Context
	{
		public:
			TestContext(std::shared_ptr<AppInstance> appInstance);
			~TestContext();

			virtual std::shared_ptr<AppInstance> GetAppInstance() override;
			virtual std::shared_ptr<Domain> GetDomain() override;
		private:
			std::shared_ptr<AppInstance> mAppInstance;
	};
};

#endif
