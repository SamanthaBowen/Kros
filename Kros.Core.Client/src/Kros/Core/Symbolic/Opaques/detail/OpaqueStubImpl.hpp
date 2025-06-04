#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp

#include "Kros/Core/Symbolic/Opaques/OpaqueId.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"

namespace Kros::Core::detail
{
	class OpaqueManagerImpl;
	class OpaqueClassImpl;

	class OpaqueStubImpl
	{
		friend OpaqueManagerImpl;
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
