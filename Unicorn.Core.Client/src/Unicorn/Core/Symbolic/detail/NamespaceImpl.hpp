#ifndef Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp
#define Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp

#include <unordered_map>
#include <Unicorn/Utils/poly_any.hpp>

#include "Unicorn/Core/Symbolic/Symbol.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"
#include "UniqueImpl.hpp"

namespace Unicorn
{
namespace Core
{
	namespace detail
	{
		class RemoteObjectManager;
	}

	namespace Symbolic
	{
		class Namespace;

		namespace detail
		{
			class NamespaceImpl :
				public UniqueImpl
			{
				friend class Symbolic::Namespace;
				friend class Core::detail::RemoteObjectManager;

				public:
					Utils::poly_any<Expressions::Expression> GetIdentifier() const;
				private:
					// TODO: More efficent vector by symbol index.
					std::unordered_map<Symbol, SymbolicObject> mMembers;

					NamespaceImpl(RemoteReference reference);
					NamespaceImpl(const Expressions::Expression &identifier);
			};
		}
	}
}
}

#endif
