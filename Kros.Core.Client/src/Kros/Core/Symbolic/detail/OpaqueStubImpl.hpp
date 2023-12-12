#ifndef Kros_Core_Symbolic_detail_OpaqueStubImpl_hpp
#define Kros_Core_Symbolic_detail_OpaqueStubImpl_hpp

#include "Kros/Core/Symbolic/OpaqueId.hpp"
#include "Kros/Core/Symbolic/OpaqueClass.hpp"

namespace Kros::Core::detail
{
	class OpaqueManager;
	class OpaqueClassImpl;

	class OpaqueStubImpl
	{
		friend OpaqueManager;
		friend OpaqueClassImpl;

		public:
			OpaqueStubImpl(const OpaqueStubImpl& other) = delete;
			OpaqueStubImpl(OpaqueStubImpl&& other);

			~OpaqueStubImpl();

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		protected:
			OpaqueStubImpl(OpaqueId id);
		private:
			static const struct uninitialized_class_t {} uninitialized_class;

			OpaqueId mId;
			OpaqueClass mClass;

			OpaqueStubImpl(OpaqueId id, uninitialized_class_t class_);
	};
}

#endif
