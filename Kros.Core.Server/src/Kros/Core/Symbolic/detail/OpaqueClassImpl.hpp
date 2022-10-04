#ifndef Kros_Core_Symbolic_detail_OpaqueClassImpl_hpp
#define Kros_Core_Symbolic_detail_OpaqueClassImpl_hpp

#include <memory>
#include <unordered_set>
#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/Opaque.hpp"

namespace Kros::Core
{
	class OpaqueClass;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl :
		public virtual Opaque
	{
		friend OpaqueClass;

		public:
			OpaqueClassImpl(/* TODO: OpaqueClassInfo */);

			bool SubtypeOf(const OpaqueClassImpl* type) const;
		private:
			static std::shared_ptr<OpaqueClassImpl> GenerateOpaqueClassOpaqueClassImpl();

			OpaqueClassImpl(Opaque::uninitialized_class_t class_);
	};
}

#endif
