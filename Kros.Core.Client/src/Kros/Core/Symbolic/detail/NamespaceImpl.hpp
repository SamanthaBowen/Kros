#ifndef Kros_Core_Symbolic_detail_NamespaceImpl_hpp
#define Kros_Core_Symbolic_detail_NamespaceImpl_hpp

#include <unordered_map>
#include <Kros/Utils/poly_any.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/SymbolicObject.hpp"
#include "Kros/Core/Symbolic/Expressions/Expression.hpp"
#include "UniqueImpl.hpp"

namespace Kros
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
