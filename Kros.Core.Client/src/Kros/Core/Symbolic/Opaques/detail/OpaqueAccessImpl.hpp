#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueAccessImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueAccessImpl_hpp

#include <Kros/Core/Symbolic/Opaques/OpaqueStub.hpp>

namespace Kros::Core::detail
{
	class OpaqueManagerImpl;
	class OpaqueClassImpl;

	class OpaqueAccessImpl
	{
		friend OpaqueManagerImpl;
		friend OpaqueClassImpl;

		public:
			OpaqueAccessImpl(const OpaqueAccessImpl& other) = delete;
			OpaqueAccessImpl(OpaqueAccessImpl&& other);

			~OpaqueAccessImpl();

			OpaqueStub GetStub() const;

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		private:
			OpaqueStub mStub;

			OpaqueAccessImpl(OpaqueStub stub);
	};

	inline OpaqueAccessImpl::OpaqueAccessImpl(OpaqueStub stub) :
		mStub(std::move(stub))
	{
	}

	inline OpaqueStub OpaqueAccessImpl::GetStub() const
	{
		return mStub;
	}

	inline OpaqueId OpaqueAccessImpl::GetId() const
	{
		return mStub.GetId();
	}

	inline const OpaqueClass& OpaqueAccessImpl::GetClass() const
	{
		return mStub.GetClass();
	}
}

#endif
