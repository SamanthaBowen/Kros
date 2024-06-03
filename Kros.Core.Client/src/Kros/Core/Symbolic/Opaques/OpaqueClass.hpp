#ifndef Kros_Core_Symbolic_Opaques_OpaqueClass_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClass_hpp

#include <memory>

namespace Kros::Core
{
	class Object;
	class Opaque;
	class OpaqueClassInfo;

	namespace detail
	{
		class OpaqueStubImpl;
		class OpaqueClassImpl;

		template <typename T, typename Enabled>
		struct Serializer;

		template <typename T, typename Enabled>
		struct SymbolicTraits;
	}

	class OpaqueClass
	{
		friend Opaque;
		friend detail::OpaqueStubImpl;
		friend detail::OpaqueClassImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		template <typename T, typename Enabled>
		friend struct detail::SymbolicTraits;

		public:
			static OpaqueClass symbolic_type();
			static OpaqueClass Create(OpaqueClassInfo info);
			static OpaqueClass Create();

			explicit OpaqueClass(std::shared_ptr<Opaque> other);
			explicit OpaqueClass(Object other);
			~OpaqueClass();

			operator std::shared_ptr<Opaque>() const;
			operator Object() const;

			bool operator ==(const OpaqueClass& rhs) const;
			bool operator !=(const OpaqueClass& rhs) const;
			bool operator <(const OpaqueClass& rhs) const;
			// TODO: operator <=>

			size_t hash_code() const;

			OpaqueClassInfo GetInfo() const;
			bool SubtypeOf(const OpaqueClass& type) const;
		private:
			std::shared_ptr<detail::OpaqueClassImpl> mImpl;

			OpaqueClass(std::shared_ptr<detail::OpaqueClassImpl> impl);
			OpaqueClass(std::nullptr_t impl);
	};

	inline bool OpaqueClass::operator ==(const OpaqueClass& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueClass::operator !=(const OpaqueClass& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline bool OpaqueClass::operator <(const OpaqueClass& rhs) const
	{
		// TODO: comapre IDs not pointers?
		return mImpl < rhs.mImpl;
	}

	inline size_t OpaqueClass::hash_code() const
	{
		return std::hash<std::shared_ptr<const detail::OpaqueClassImpl>>()(mImpl);
	}
};

#include <Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp>

namespace Kros::Core
{
	inline OpaqueClass OpaqueClass::Create()
	{
		return Create(OpaqueClassInfo());
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueClass>
	{
		inline size_t operator ()(const Kros::Core::OpaqueClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
