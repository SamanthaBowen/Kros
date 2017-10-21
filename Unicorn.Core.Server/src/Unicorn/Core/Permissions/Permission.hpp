#ifndef Unicorn_Core_Permissions_Permission_hpp
#define Unicorn_Core_Permissions_Permission_hpp

#include <boost/any.hpp>
#include <Unicorn/Core/Symbolic/SymbolicNamespace.hpp>
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

namespace Unicorn
{
namespace Core
{
namespace Permissions
{
	class RootPermission;

	class Permission
	{
		public:
			virtual ~Permission() = default;

			// These are not overridden outside of the server.
			virtual Permission *clone() const& = 0;
			virtual Permission *clone() && = 0;
			virtual Symbolic::SymbolicNamespace GetClass() const { return Symbolic::SymbolicNamespace(typeid(this)); }
			virtual Symbolic::SymbolicObject GetCanonicalArgument() const = 0;

			bool ImpliedBy(const Permission &other) const;
		private:
			virtual bool ImpliedByNonRoot(const Permission &other) const = 0;
	};
}
}
}

#endif
