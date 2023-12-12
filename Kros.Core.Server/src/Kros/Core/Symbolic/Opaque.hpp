#ifndef Kros_Core_Symbolic_Opaque_hpp
#define Kros_Core_Symbolic_Opaque_hpp

#include <memory>

#include <Kros/Core/Symbolic/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/OpaqueStub.hpp>
#include <Kros/Core/Symbolic/detail/OpaqueAccessImpl.hpp>
#include <Kros/Core/Symbolic/detail/OpaqueStubImpl.hpp>

namespace Kros::Core
{
	namespace detail
	{
		class OpaqueClassImpl;
		class OpaqueManager;
	}

	class Opaque :
		public detail::OpaqueStubImpl, public std::enable_shared_from_this<Opaque>
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueManager;

		public:
			virtual ~Opaque();

			OpaqueAccess GetAccess();
			OpaqueStub GetStub();
		protected:
			Opaque(OpaqueClass class_);
		private:
			static Opaque* Get(OpaqueId id);

			Opaque(uninitialized_class_t class_);
	};

	inline OpaqueAccess Opaque::GetAccess()
	{
		return std::shared_ptr<detail::OpaqueAccessImpl>(shared_from_this());
	}

	inline OpaqueStub Opaque::GetStub()
	{
		return std::shared_ptr<detail::OpaqueStubImpl>(shared_from_this());
	}
}

#endif
