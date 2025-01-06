#ifndef Kros_Core_Symbolic_Object_hpp
#define Kros_Core_Symbolic_Object_hpp

#include <set>
#include <unordered_set>
#include <vector>
#include <Kros/Utils/Hash/hash.hpp>

#include "Nullable.hpp"
#include "Kros/Core/Symbolic/detail/ObjectData.hpp"

namespace Kros::Core
{
	class Class;
	class DataClass;
	class ConceptClass;
	class Symbol;
	class InterfaceDefinition;
	class SymbolDefinition;
	class Function;
	struct Lambda;
	class IntrinsicFunc;
	struct ReturnProc;
	class Struct;

	// Fiat Objects
	class FiatConceptClass;
	class FiatDataClass;

	// Opaques
	class Constructor;
	class Opaque;
	class OpaqueAccess;
	class OpaqueStub;
	class OpaqueClass;
	class OpaqueClassInfo;
	struct OpaqueClassInit;
	struct OpaqueClassCreation;
	struct OpaqueProc;
	struct OpaqueConstructor;
	struct ConstructorInfo;

	struct RootObject;
	class Expression;
	struct Void;

	namespace Expressions
	{
		struct Access;
		struct Apply;
		struct Literal;
		struct Placeholder;
		struct ComposeLambda;
		struct ComposeList;
		struct ComposeStruct;
	}

	class Object;
	class Context;

	namespace ThisContext
	{
		Object Evaluate(const Expression& expression);
	}

	namespace detail
	{
		class DataClassImpl;

		template <typename T, typename Enabled>
		struct Serializer;

		template <typename T, typename Enabled>
		struct SymbolicTraits;

		template <typename T, typename Enabled = void>
		class ObjectCaster;
	}

	class Object
	{
		friend Context;
		friend ConceptClass;
		friend Function;
		friend Constructor;
		friend Object ThisContext::Evaluate(const Expression& expression);
		friend detail::DataClassImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		template <typename T, typename Enabled>
		friend struct detail::SymbolicTraits;

		template <typename T, typename Enabled>
		friend class detail::ObjectCaster;

		public:
			// Basic
			Object(Void other);
			Object(bool other);
			Object(int32_t other);
			Object(uint32_t other);
			Object(int64_t other);
			Object(uint64_t other);
			// Fiat Objects
			Object(FiatConceptClass other);
			Object(FiatDataClass other);
			// Functions and Procedures
			Object(Lambda other);
			Object(IntrinsicFunc other);
			Object(ReturnProc other);
			// Structures
			Object(const Struct& other);
			// Opaques
			Object(std::shared_ptr<Opaque> other);
			explicit Object(Opaque* other);
			Object(OpaqueAccess other);
			Object(OpaqueStub other);
			Object(const OpaqueClassInfo& other);
			Object(const OpaqueClassInit& other);
			Object(const OpaqueClassCreation& other);
			Object(OpaqueProc other);
			Object(OpaqueConstructor other);
			Object(ConstructorInfo other);
			// Collections
			Object(std::vector<Object> other);
			Object(std::unordered_multiset<Object> other);
			// Reflection
			Object(Symbol other);
			Object(Interface other);
			Object(Subsymbol other);
			Object(InterfaceDefinition other);
			Object(SymbolDefinition other);
			Object(Expression other);
			Object(Expressions::Access other);
			Object(Expressions::Apply other);
			Object(Expressions::Literal other);
			Object(Expressions::Placeholder other);
			Object(Expressions::ComposeLambda other);
			Object(Expressions::ComposeList other);
			Object(Expressions::ComposeStruct other);
			// Misc
			Object(RootObject other);
			// TODO: Optimize to take a empty struct Nullable<void>.
			Object(std::nullptr_t other);
			// TODO: other types
			// Custom
			template <typename T>
			Object(const T& other);
			template <typename T>
			Object(const std::vector<T>& other);
			template <typename... T>
			Object(const std::tuple<T...>& other);
			template <typename Key, typename Hash>
			Object(const std::unordered_multiset<Key, Hash>& other);
			template <typename Key, typename Hash>
			Object(const std::unordered_set<Key, Hash>& other);
			template <typename Key, typename Compare>
			Object(const std::multiset<Key, Compare>& other);
			template <typename Key, typename Compare>
			Object(const std::set<Key, Compare>& other);
			template <typename T, typename Enabled = std::enable_if_t<std::is_base_of_v<Opaque, T>>>
			Object(const std::shared_ptr<T>& other);

			bool operator ==(const Object& rhs) const;
			bool operator !=(const Object& rhs) const;

			size_t hash_code() const;
			std::string to_literal_string() const;

			// TODO: Replace return type with std::strong_ordering.
			int arbitrary_compare(const Object& rhs) const;

			DataClass GetDataClass() const;
			bool Is(const Class& type) const;
			bool Is(const DataClass& type) const;
			bool Is(const ConceptClass& type) const;
			bool Is(const OpaqueClass& type) const;

			template <typename T>
			bool Is() const;

			Object GetOverride(Symbol field) const;
		private:
			detail::ObjectData mData;

			Object(detail::ObjectData data);
			Object(detail::ObjectDataView data);
			Object(DataClass dataClass, Symbol canonicalField, Object canonicalFieldValue);

			operator detail::ObjectData() &&;
	};

	inline bool Object::operator ==(const Object& rhs) const
	{
		return
			(mData.Type == rhs.mData.Type) and
			(mData.CanonicalEncoded == rhs.mData.CanonicalEncoded);
	}

	inline bool Object::operator !=(const Object& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t Object::hash_code() const
	{
		// TODO: If encoding type is different, but data class is the same, we may need extra steps.
		return Utils::combined_hash(mData.Type, mData.CanonicalEncoded);
	}

	inline int Object::arbitrary_compare(const Object& rhs) const
	{
		const auto typeOrdering = mData.Type.arbitrary_compare(rhs.mData.Type);

		if (typeOrdering != 0)
			return typeOrdering;
		else
		{
			// TODO: Replace with <=>.
			if (mData.CanonicalEncoded < rhs.mData.CanonicalEncoded)
				return -1;
			else if (mData.CanonicalEncoded > rhs.mData.CanonicalEncoded)
				return 1;
			else
				return 0;
		}
	}

	template <typename T>
	auto object_cast(const Object& obj) -> decltype(detail::ObjectCaster<T>::FromObject(std::declval<const Object&>()));

	template <typename T>
	auto object_cast(Object&& obj) -> decltype(detail::ObjectCaster<T>::FromObject(std::declval<Object&&>()));

	// HACK: Have this defined here instead of Nullable.hpp so that header can be included without this header.
	template <typename T>
	Nullable<T>::operator Object() const
	{
		if (mValue)
			return *mValue;
		else
			return nullptr;
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Object>
	{
		inline size_t operator ()(const Kros::Core::Object& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/detail/ObjectCaster.hpp"

namespace Kros::Core
{
	template <typename T>
	auto object_cast(const Object& obj) -> decltype(detail::ObjectCaster<T>::FromObject(std::declval<const Object&>()))
	{
		return detail::ObjectCaster<T>::FromObject(obj);
	}

	template <typename T>
	auto object_cast(Object&& obj) -> decltype(detail::ObjectCaster<T>::FromObject(std::declval<Object&&>()))
	{
		return detail::ObjectCaster<T>::FromObject(std::move(obj));
	}

	template <typename T>
	inline Object::Object(const T& other) :
		Object(detail::ObjectCaster<T>::ToObject(other))
	{
	}

	template <typename T>
	inline Object::Object(const std::vector<T>& other) :
		Object(detail::ObjectCaster<std::vector<T>>::ToObject(other))
	{
	}

	template <typename... T>
	inline Object::Object(const std::tuple<T...>& other) :
		Object(detail::ObjectCaster<std::tuple<T...>>::ToObject(other))
	{
	}

	template <typename Key, typename Hash>
	inline Object::Object(const std::unordered_multiset<Key, Hash>& other) :
		Object(detail::ObjectCaster<std::unordered_multiset<Key, Hash>>::ToObject(other))
	{
	}

	template <typename Key, typename Hash>
	inline Object::Object(const std::unordered_set<Key, Hash>& other) :
		Object(detail::ObjectCaster<std::unordered_set<Key, Hash>>::ToObject(other))
	{
	}

	template <typename Key, typename Compare>
	inline Object::Object(const std::multiset<Key, Compare>& other) :
		Object(detail::ObjectCaster<std::multiset<Key, Compare>>::ToObject(other))
	{
	}

	template <typename Key, typename Compare>
	inline Object::Object(const std::set<Key, Compare>& other) :
		Object(detail::ObjectCaster<std::set<Key, Compare>>::ToObject(other))
	{
	}

	template <typename T, typename Enabled>
	inline Object::Object(const std::shared_ptr<T>& other) :
		Object(std::static_pointer_cast<Opaque>(other))
	{
	}
}

namespace Kros::Core
{
	template <typename T>
	inline bool Object::Is() const
	{
		return detail::SymbolicTraits<T, void>::Is(mData);
	}
}

#endif
