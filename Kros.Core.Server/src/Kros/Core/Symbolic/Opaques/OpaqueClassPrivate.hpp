#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassPrivate_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassPrivate_hpp

#include <memory>

namespace Kros::Core
{
	class BaseConstructor;
	class Object;
	class Opaque;
	class OpaqueStub;
	class OpaqueClass;
	class OpaqueConstructorFunc;
	class OpaqueConstructorFuncData;

	namespace detail
	{
		class OpaqueClassImpl;
		class OpaqueClassPrivateImpl;

		template <typename T>
		class OpaqueClassExport;

		template <typename T, typename Enabled>
		struct Serializer;
	}

	template <typename T = void>
	class OpaqueClassPrivate;

	template <>
	class OpaqueClassPrivate<void>
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueClassPrivateImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		public:
			static OpaqueClass symbolic_type();

			OpaqueClassPrivate(const OpaqueClassPrivate& other) = default;
			OpaqueClassPrivate(OpaqueClassPrivate&& other) = default;
			explicit OpaqueClassPrivate(std::shared_ptr<Opaque> other);
			explicit OpaqueClassPrivate(Object other);

			~OpaqueClassPrivate();

			operator std::shared_ptr<Opaque>() const;
			operator Object() const;

			bool operator ==(const OpaqueClassPrivate& rhs) const;
			bool operator !=(const OpaqueClassPrivate& rhs) const;

			size_t hash_code() const;

			OpaqueClass GetObject() const;
			OpaqueConstructorFunc CreateOpaqueConstructorFunc(OpaqueConstructorFuncData data);
			void ConstructBase(BaseConstructor baseConstructor, OpaqueStub stub);
		private:
			std::shared_ptr<detail::OpaqueClassPrivateImpl> mImpl;

			OpaqueClassPrivate(std::shared_ptr<detail::OpaqueClassPrivateImpl> impl);
	};

	template <typename T>
	class OpaqueClassPrivate :
		public OpaqueClassPrivate<void>
	{
		friend class detail::OpaqueClassExport<T>;

		public:
			OpaqueClassPrivate(const OpaqueClassPrivate<T>& other) = default;
			OpaqueClassPrivate(OpaqueClassPrivate<T>&& other) = default;
			// TODO: explicit OpaqueClassPrivate(std::shared_ptr<Opaque> other);
			// TODO: explicit OpaqueClassPrivate(Object other);

			OpaqueConstructorFunc CreateOpaqueConstructorFunc();
			// TODO: void ConstructBase<Base>(BaseConstructor<Base> baseConstructor, OpaqueStub stub);
		private:
			explicit OpaqueClassPrivate(OpaqueClassPrivate<void>&& other);
	};

	inline bool OpaqueClassPrivate<void>::operator ==(const OpaqueClassPrivate& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueClassPrivate<void>::operator !=(const OpaqueClassPrivate& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueClassPrivate<void>::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueClassPrivateImpl>>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueClassPrivate<void>>
	{
		inline size_t operator ()(const Kros::Core::OpaqueClassPrivate<void>& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "detail/OpaqueConstructorFuncExport.hpp"

namespace Kros::Core
{
	template <typename T>
	inline OpaqueConstructorFunc OpaqueClassPrivate<T>::CreateOpaqueConstructorFunc()
	{
		detail::OpaqueConstructorFuncExport<T>::GenerateConstructorFunction(*this);
	}
}

#include <Kros/Core/Symbolic/Opaques/OpaqueStub.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#endif
