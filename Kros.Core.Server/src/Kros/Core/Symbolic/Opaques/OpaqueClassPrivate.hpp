#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassPrivate_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassPrivate_hpp

#include <memory>

#include "detail/OpaqueClassPrivateBase.hpp"

namespace Kros::Core
{
	template <typename T>
	class OpaqueClassPrivate :
		public OpaqueClassPrivate<void>
	{
		friend class detail::OpaqueClassExport<T>;

		public:
			OpaqueClassPrivate(const OpaqueClassPrivate<T>& other) = default;
			OpaqueClassPrivate(OpaqueClassPrivate<T>&& other) = default;
			// TODO: explicit OpaqueClassPrivate(std::shared_ptr<Opaque> other);
			// TODO: explicit OpaqueClassPrivate(Object other);

			OpaqueConstructorFunc CreateOpaqueConstructorFunc();
			// TODO: void ConstructBase<Base>(BaseConstructor<Base> baseConstructor, OpaqueStub stub);
		private:
			explicit OpaqueClassPrivate(OpaqueClassPrivate<void>&& other);
	};
}

#include "detail/OpaqueConstructorFuncExport.hpp"

namespace Kros::Core
{
	template <typename T>
	inline OpaqueConstructorFunc OpaqueClassPrivate<T>::CreateOpaqueConstructorFunc()
	{
		detail::OpaqueConstructorFuncExport<T>::GenerateConstructorFunction(*this);
	}
}

#endif
