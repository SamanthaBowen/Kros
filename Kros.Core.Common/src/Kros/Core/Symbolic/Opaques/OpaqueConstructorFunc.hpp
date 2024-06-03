#ifndef Kros_Core_Symbolic_Opaques_OpaqueConstructorFunc_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueConstructorFunc_hpp

#include <memory>

namespace Kros::Core
{
	class ConstructorInfo;
	class Object;
	class Opaque;
	class OpaqueConstructor;
	class OpaqueClass;

	namespace detail
	{
		class OpaqueClassImpl;
		class OpaqueClassPrivateImpl;
		class OpaqueConstructorFuncImpl;
		class OpaqueStubImpl;

		template <typename T, typename Enabled>
		struct Serializer;

		template <typename T, typename Enabled>
		struct SymbolicTraits;
	}

	class OpaqueConstructorFunc
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueClassPrivateImpl;
		friend detail::OpaqueConstructorFuncImpl;
		friend detail::OpaqueStubImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		template <typename T, typename Enabled>
		friend struct detail::SymbolicTraits;

		public:
			static OpaqueClass symbolic_type();

			~OpaqueConstructorFunc();

			operator std::shared_ptr<Opaque>() const;
			operator Object() const;

			bool operator ==(const OpaqueConstructorFunc& rhs) const;
			bool operator !=(const OpaqueConstructorFunc& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;

			OpaqueConstructor Apply(Object arg) const;
		private:
			std::shared_ptr<detail::OpaqueConstructorFuncImpl> mImpl;

			OpaqueConstructorFunc(std::shared_ptr<detail::OpaqueConstructorFuncImpl> impl);
	};

	inline bool OpaqueConstructorFunc::operator ==(const OpaqueConstructorFunc& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueConstructorFunc::operator !=(const OpaqueConstructorFunc& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueConstructorFunc::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueConstructorFuncImpl>>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueConstructorFunc>
	{
		inline size_t operator ()(const Kros::Core::OpaqueConstructorFunc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp"
#include "ConstructorInfo.hpp"
#include "OpaqueConstructor.hpp"

#endif
