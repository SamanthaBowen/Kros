#ifndef Kros_Core_Permissions_Permission_hpp
#define Kros_Core_Permissions_Permission_hpp

#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>

namespace Kros::Core
{
	class Permission :
		public Utils::cloneable<Permission>, public Utils::equatable<Permission>
	{
		public:
			virtual ~Permission() = default;

			bool ImpliedBy(const Permission &other) const;
		private:
			virtual bool ImpliedByNonRoot(const Permission &other) const = 0;
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Permission>
	{
		inline size_t operator ()(const Kros::Core::Permission& obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
