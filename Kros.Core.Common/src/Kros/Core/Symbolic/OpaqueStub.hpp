#ifndef Kros_Core_Symbolic_OpaqueStub_hpp
#define Kros_Core_Symbolic_OpaqueStub_hpp

#include <cstddef>
#include <memory>
#include "OpaqueId.hpp"

namespace Kros::Core
{
	class Opaque;
	class OpaqueClass;

	namespace detail
	{
		class OpaqueManager;
		class OpaqueClassImpl;
		class OpaqueStubImpl;
	}

	class OpaqueStub
	{
		friend Opaque;
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueManager;

		public:
			OpaqueStub(const OpaqueStub& other) = default;
			OpaqueStub(OpaqueStub&& other) = default;

			~OpaqueStub();

			OpaqueStub& operator =(const OpaqueStub& other) = default;
			OpaqueStub& operator =(OpaqueStub&& other) = default;

			bool operator ==(const OpaqueStub& rhs) const;
			bool operator !=(const OpaqueStub& rhs) const;

			size_t hash_code() const;

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		private:
			std::shared_ptr<detail::OpaqueStubImpl> mImpl;

			OpaqueStub(std::shared_ptr<detail::OpaqueStubImpl> impl);

			operator std::shared_ptr<detail::OpaqueStubImpl>() const&;
			operator std::shared_ptr<detail::OpaqueStubImpl>() &&;
	};

	inline OpaqueStub::OpaqueStub(std::shared_ptr<detail::OpaqueStubImpl> impl) :
		mImpl(std::move(impl))
	{
	}

	inline OpaqueStub::operator std::shared_ptr<detail::OpaqueStubImpl>() const&
	{
		return mImpl;
	}

	inline OpaqueStub::operator std::shared_ptr<detail::OpaqueStubImpl>() &&
	{
		return std::move(mImpl);
	}

	inline bool OpaqueStub::operator ==(const OpaqueStub& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueStub::operator !=(const OpaqueStub& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueStub::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueStubImpl>>()(mImpl);
	}
}

#include <Kros/Core/Symbolic/OpaqueClass.hpp>

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueStub>
	{
		inline size_t operator ()(const Kros::Core::OpaqueStub& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
