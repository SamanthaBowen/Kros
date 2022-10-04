#ifndef Kros_Core_Symbolic_detail_OpaqueStub_hpp
#define Kros_Core_Symbolic_detail_OpaqueStub_hpp

#include "Kros/Core/Symbolic/OpaqueClass.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueId.hpp"

namespace Kros::Core::detail
{
	class OpaqueManager;
	class OpaqueClassImpl;

	class OpaqueStub
	{
		friend OpaqueManager;
		friend OpaqueClassImpl;

		public:
			OpaqueStub(const OpaqueStub& other) = delete;
			OpaqueStub(OpaqueStub&& other);

			~OpaqueStub();

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		protected:
			OpaqueStub(OpaqueId id);
		private:
			static const struct uninitialized_class_t {} uninitialized_class;

			OpaqueId mId;
			OpaqueClass mClass;

			OpaqueStub(OpaqueId id, uninitialized_class_t class_);
	};
}

#endif
