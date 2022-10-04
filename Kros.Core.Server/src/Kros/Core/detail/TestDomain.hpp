#ifndef Kros_Core_detail_TestDomain_hpp
#define Kros_Core_detail_TestDomain_hpp

#include <memory>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/System.hpp"

namespace Kros::Core::detail
{
	class TestDomain :
		public Domain
	{
		public:
			TestDomain(std::shared_ptr<System> system);
			~TestDomain();
		private:
			struct Impl;
			
			std::unique_ptr<Impl> mImpl;
	};
};

#endif
