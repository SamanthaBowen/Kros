#ifndef Kros_Core_Symbolic_OpaqueClass_hpp
#define Kros_Core_Symbolic_OpaqueClass_hpp

#include <memory>

namespace Kros::Core
{
	class Object;
	class Opaque;

	namespace detail
	{
		class OpaqueStub;
		class OpaqueClassImpl;

		template <typename T, typename Enabled>
		struct Serializer;
	}

	class OpaqueClass
	{
		friend Opaque;
		friend detail::OpaqueStub;
		friend detail::OpaqueClassImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		public:
			static OpaqueClass symbolic_type();
			static OpaqueClass Create(/* TODO: Base(s) or OpaqueClassInfo */);

			explicit OpaqueClass(std::shared_ptr<Opaque> other);
			explicit OpaqueClass(Object other);
			~OpaqueClass();

			operator std::shared_ptr<Opaque>() const;
			operator Object() const;

			bool operator ==(const OpaqueClass& rhs) const;
			bool operator !=(const OpaqueClass& rhs) const;

			size_t hash_code() const;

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

	inline size_t OpaqueClass::hash_code() const
	{
		return std::hash<std::shared_ptr<const detail::OpaqueClassImpl>>()(mImpl);
	}
};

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
