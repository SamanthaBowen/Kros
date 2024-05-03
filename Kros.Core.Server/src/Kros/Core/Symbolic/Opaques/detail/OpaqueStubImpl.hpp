#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp

#include <variant>

#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>

namespace Kros::Core
{
	class Opaque;
	class OpaqueConstructor;
	class OpaqueConcreteConstructor;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl;
	class OpaqueClassPrivateImpl;
	class OpaqueManager;

	class OpaqueStubImpl :
		public std::enable_shared_from_this<OpaqueStubImpl>
	{
		friend Opaque;
		friend OpaqueClassImpl;
		friend OpaqueClassPrivateImpl;
		friend OpaqueManager;

		public:
			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;

			~OpaqueStubImpl();
		private:
			struct CreatingStateImpl;
			struct DestructingStateImpl;

			struct CreatingState { CreatingState(); std::unique_ptr<CreatingStateImpl> Impl; };
			struct DestructingState { DestructingState(); std::unique_ptr<DestructingStateImpl> Impl; };

			static OpaqueStub Get(OpaqueId id);

			OpaqueId mId;
			OpaqueClass mClass;
			std::variant<CreatingState, DestructingState> mState;

			OpaqueStubImpl(OpaqueClass class_);
			OpaqueStubImpl(Opaque::uninitialized_class_t class_);

			bool GetIsConstructed(OpaqueClass class_) const;
			void Construct(OpaqueConcreteConstructor constructor);
			void ConstructBase(OpaqueConstructor constructor);

			OpaqueConstructor GetConstructor(OpaqueClass class_) const;

			template <typename T>
			OpaqueConstructor GetConstructor(OpaqueClass class_) const;

			bool GetIsInitialized(OpaqueClass class_) const;
			void Initialize(std::shared_ptr<Opaque> constructed);

			void Destruct();
	};

	inline OpaqueId OpaqueStubImpl::GetId() const
	{
		return mId;
	}
}

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructor.hpp>

namespace Kros::Core::detail
{
	template <typename T>
	inline OpaqueConstructor OpaqueStubImpl::GetConstructor(OpaqueClass class_) const
	{
		return GetConstructor(T::symbolic_type());
	}
}

#endif
