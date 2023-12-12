#include <Kros/Core/Symbolic/OpaqueId.hpp>
#include <Kros/Core/Symbolic/OpaqueClass.hpp>

#ifndef Kros_Core_Symbolic_detail_OpaqueStubImpl_hpp
#define Kros_Core_Symbolic_detail_OpaqueStubImpl_hpp

namespace Kros::Core
{
	class Opaque;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl;

	class OpaqueStubImpl
	{
		friend Opaque;
		friend OpaqueClassImpl;

		public:
			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		protected:
			OpaqueStubImpl(OpaqueClass class_);

			virtual ~OpaqueStubImpl();
		private:
			struct InitializationState;

			static struct uninitialized_class_t {} uninitialized_class;

			OpaqueId mId;
			OpaqueClass mClass;
			std::unique_ptr<InitializationState> mInitializationState;

			OpaqueStubImpl(uninitialized_class_t class_);
			void Initialize(OpaqueClass class_, Object argument);
			bool GetIsInitialized(OpaqueClass class_) const;
			void SetInitializationArgument(OpaqueClass class_, Object argument);
	};

	inline OpaqueId OpaqueStubImpl::GetId() const
	{
		return mId;
	}
}

#endif
