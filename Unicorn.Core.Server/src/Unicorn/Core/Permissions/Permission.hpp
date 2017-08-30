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

			virtual Symbolic::Literal GetType() { return Symbolic::Literal(typeid(this)); }
			virtual boost::any GetSubdata() const = 0;

			bool ImpliedBy(const Permission &other) const;
		private:
			virtual bool ImpliedByNonRoot(const Permission &other) const = 0;
	};
}
}
}

#endif
