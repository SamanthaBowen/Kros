#ifndef Unicorn_Core_Permissions_Permission_hpp
#define Unicorn_Core_Permissions_Permission_hpp

#include <boost/any.hpp>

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

			// TODO: virtual Symbolic::Literal GetType() { return Literal::Get<std::type_info>(typeid(this)); }
			virtual boost::any GetSubdata() const;

			inline bool ImpliedBy(const Permission &other) const
			{
				if (dynamic_cast<const RootPermission *>(&other))
					return true;
				else
					return ImpliedByNonRoot(other);
			}
		private:
			virtual bool ImpliedByNonRoot(const Permission &other) const;
	};
}
}
}

#include "RootPermission.hpp"

#endif
