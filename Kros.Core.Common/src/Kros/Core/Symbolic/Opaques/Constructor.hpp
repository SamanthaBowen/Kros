#ifndef Kros_Core_Symbolic_Opaques_Constructor_hpp
#define Kros_Core_Symbolic_Opaques_Constructor_hpp

#include "OpaqueConstructor.hpp"

namespace Kros::Core
{
	class Object;
	class ConcreteConstructor;

	namespace detail
	{
		template <typename T, typename Enabled>
		struct ObjectCaster;
	}

	class Constructor
	{
		friend ConcreteConstructor;

		template <typename T, typename Enabled>
		friend struct detail::ObjectCaster;

		public:
			template <typename S>
			friend auto& operator <<(S& lhs, const Constructor& rhs)
			{
				return lhs << rhs.to_string();
			}

			Constructor(OpaqueConstructor other);

			operator Object() const;
			explicit operator OpaqueConstructor() const;

			bool operator ==(const Constructor& rhs) const;
			bool operator !=(const Constructor& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;
		private:
			using ConstructorVariant =
				std::variant
				<
					OpaqueConstructor
				>;

			ConstructorVariant mValue;

			Constructor(ConstructorVariant value);

			OpaqueConstructor ResolveToOpaque() const&;
			OpaqueConstructor ResolveToOpaque() &&;
	};

	inline Constructor::Constructor(OpaqueConstructor other) :
		mValue(std::move(other))
	{
	}

	inline bool Constructor::operator ==(const Constructor& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool Constructor::operator !=(const Constructor& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t Constructor::hash_code() const
	{
		return std::hash<ConstructorVariant>()(mValue);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Constructor>
	{
		inline size_t operator ()(const Kros::Core::Constructor& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Object.hpp"

#endif
