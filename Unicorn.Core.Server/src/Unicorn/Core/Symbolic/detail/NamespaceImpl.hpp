#ifndef Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp
#define Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp

#include <Unicorn/Utils/poly.hpp>

#include "UniqueImpl.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class NamespaceImpl :
		public UniqueImpl
	{
		public:
			static std::shared_ptr<NamespaceImpl> GetRootNamespace();
			static std::shared_ptr<NamespaceImpl> GetNamespace(const Expressions::Expression &identifier);

			virtual ~NamespaceImpl() override;
			Utils::poly<Expressions::Expression> GetIdentifier() const;
		private:
			Utils::poly<Expressions::Expression> mIdentifier;

			NamespaceImpl(const Expressions::Expression &identifier, std::shared_ptr<Runtime> &&runtime);
	};

	inline Utils::poly<Expressions::Expression> NamespaceImpl::GetIdentifier() const
	{
		return mIdentifier;
	}
}
}
}
}

#endif
