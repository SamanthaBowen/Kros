#ifndef Kros_Core_Symbolic_detail_OpaqueClassImpl_hpp
#define Kros_Core_Symbolic_detail_OpaqueClassImpl_hpp

#include <memory>
#include <optional>
#include <unordered_set>

#include "Kros/Core/Symbolic/Opaque.hpp"
#include "Kros/Core/Symbolic/Function.hpp"

namespace Kros::Core
{
	class OpaqueClass;
	struct OpaqueClassInfo;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl :
		public Opaque
	{
		friend OpaqueClass;

		public:
			OpaqueClassImpl(OpaqueClassInfo info);

			OpaqueClassInfo GetInfo() const;
			bool SubtypeOf(const OpaqueClassImpl* type) const;
			std::shared_ptr<Opaque> CreateInstance(Object argument) const;
			// TODO: void InitializeInstance(std::shared_ptr<Opaque> opaque, Object argument);
		private:
			static std::shared_ptr<OpaqueClassImpl> GenerateOpaqueClassOpaqueClassImpl();

			OpaqueClassInfo mInfo;

			std::function<std::shared_ptr<Opaque> (Object argument)> mFactory;

			// TODO: Function<Procedure (std::shared_ptr<Opaque>, Object)>
			std::optional<Function> mInitializer;

			OpaqueClassImpl(Opaque::uninitialized_class_t class_, OpaqueClassInfo info);
	};
}

#include "Kros/Core/Symbolic/OpaqueClassInfo.hpp"

#endif
