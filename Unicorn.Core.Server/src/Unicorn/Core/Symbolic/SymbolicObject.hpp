#ifndef Unicorn_Core_Symbolic_SymbolicObject_hpp
#define Unicorn_Core_Symbolic_SymbolicObject_hpp

#include <set>
#include <unordered_set>
#include <variant>

#include <boost/container/map.hpp>
#include <boost/container/set.hpp>
#include <boost/container/vector.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include "SymbolRef.hpp"
#include "SymbolicType.hpp"
#include "SymbolicCanonical.hpp"
#include "SymbolicStruct.hpp"
#include "Exceptions/BadSymbolicCast.hpp"
#include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	namespace detail
	{
		template <typename T>
		struct ValueGetter;
	}

	namespace Codecs
	{
		class ObjectCodec;
	}

	class SymbolicObject
	{
		template <typename T>
		friend struct detail::ValueGetter;

		friend class Codecs::ObjectCodec;

		private:
			using Variant =
				std::variant
				<
					std::nullptr_t,
					std::monostate,
					bool,
					int64_t,
					uint64_t,
					double,
					boost::container::vector<SymbolicObject>,
					boost::container::vector<SymbolicObject>,
					boost::container::set<SymbolicObject>,
					SymbolicStruct,
					Utils::Text::utf8,
					SymbolRef,
					Utils::poly<Expressions::Expression>,
					SymbolicType,
					SymbolicCanonical,
					std::shared_ptr<RemoteObject>
				>;

			static_assert(std::is_copy_constructible_v<std::nullptr_t>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<std::monostate>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<bool>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<int64_t>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<uint64_t>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<double>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<boost::container::vector<SymbolicObject>>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<boost::container::set<SymbolicObject>>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<SymbolicStruct>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<Utils::Text::utf8>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<SymbolRef>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<Utils::poly<Expressions::Expression>>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<SymbolicType>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<SymbolicCanonical>, "ASSERT FAIL");
			static_assert(std::is_copy_constructible_v<std::shared_ptr<RemoteObject>>, "ASSERT FAIL");

			static_assert(std::is_copy_assignable_v<std::nullptr_t>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<std::monostate>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<bool>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<int64_t>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<uint64_t>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<double>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<boost::container::vector<SymbolicObject>>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<boost::container::set<SymbolicObject>>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<SymbolicStruct>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<Utils::Text::utf8>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<SymbolRef>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<Utils::poly<Expressions::Expression>>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<SymbolicType>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<SymbolicCanonical>, "ASSERT FAIL");
			static_assert(std::is_copy_assignable_v<std::shared_ptr<RemoteObject>>, "ASSERT FAIL");

			enum class Catagory
			{
				Null					= 0x00,
				Unit					= 0x01,
				Bool					= 0x02,
				Int64					= 0x03,
				UInt64					= 0x04,
				Float64					= 0x05,
				Array					= 0x06,
				List					= 0x07,
				Set						= 0x08,
				Struct					= 0x09,
				Unicode					= 0x0A,
				Symbol					= 0x0B,
				Expression				= 0x0C,
				Type					= 0x0D,
				InstanceWithCanonical	= 0x0E,
				ReferencedTransient		= 0x0F,
			};

			Variant mVariant;

			constexpr Catagory GetCatagory() const
			{
				return Catagory(mVariant.index());
			}

			template <Catagory C>
			constexpr const auto &Get() const
			{
				return std::get<size_t(C)>(mVariant);
			}
		public:
			SymbolicObject(const SymbolicObject &obj);
			SymbolicObject(SymbolicObject &&obj);

			// Implicit Conversions
			SymbolicObject(const std::nullptr_t &obj);
			SymbolicObject(const std::monostate &obj);
			SymbolicObject(bool obj);
			SymbolicObject(int8_t obj);
			SymbolicObject(int16_t obj);
			SymbolicObject(int32_t obj);
			SymbolicObject(int64_t obj);
			SymbolicObject(uint8_t obj);
			SymbolicObject(uint16_t obj);
			SymbolicObject(uint32_t obj);
			SymbolicObject(uint64_t obj);
			SymbolicObject(double obj);
			SymbolicObject(const Utils::Text::utf8 &obj);
			SymbolicObject(SymbolRef obj);
			SymbolicObject(Utils::poly<Expressions::Expression> obj);
			SymbolicObject(const std::shared_ptr<Expressions::Expression> &obj);
			SymbolicObject(SymbolicType &&obj);
			SymbolicObject(SymbolicCanonical &&obj);
			SymbolicObject(std::shared_ptr<RemoteObject> &&obj);

			template <typename T, size_t L>
			SymbolicObject(const std::array<T, L> &obj);

			template <typename T, size_t L>
			SymbolicObject(const T (&obj)[L]);

			template <typename T>
			SymbolicObject(const std::vector<T> &obj);

			template <typename T>
			SymbolicObject(const std::set<T> &obj);

			template <typename T>
			SymbolicObject(const std::unordered_set<T> &obj);

			SymbolicObject &operator=(const SymbolicObject &rhs);
			SymbolicObject &operator=(SymbolicObject &&rhs);

			bool operator==(const SymbolicObject &rhs) const;
			bool operator!=(const SymbolicObject &rhs) const;
			bool operator<(const SymbolicObject &rhs) const;
			bool operator>(const SymbolicObject &rhs) const;
			bool operator<=(const SymbolicObject &rhs) const;
			bool operator>=(const SymbolicObject &rhs) const;

			size_t hash_code() const;
			Utils::Text::utf8 to_string() const;

			template <typename T>
			T Get() const;

			template <typename T>
			explicit operator T() const
			{
				return Get<T>();
			}
	};
}
}
}

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	namespace detail
	{
		template <typename T> struct ValueGetter { T operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<void> { void operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<bool> { int8_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<int8_t> { int8_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<int16_t> { int16_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<int32_t> { int32_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<int64_t> { int64_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<uint8_t> { uint8_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<uint16_t> { uint16_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<uint32_t> { uint32_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<uint64_t> { uint64_t operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<float> { float operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<double> { double operator()(const SymbolicObject &obj) const; };
		template <typename T, size_t L> struct ValueGetter<std::array<T, L>> { std::array<T, L> operator()(const SymbolicObject &obj) const; };
		template <typename T> struct ValueGetter<std::vector<T>> { std::vector<T> operator()(const SymbolicObject &obj) const; };
		template <typename T> struct ValueGetter<std::set<T>> { std::set<T> operator()(const SymbolicObject &obj) const; };
		template <typename T> struct ValueGetter<std::unordered_set<T>> { std::unordered_set<T> operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<Utils::Text::utf8> { Utils::Text::utf8 operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<SymbolRef> { SymbolRef operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<Utils::poly<Expressions::Expression>> { Utils::poly<Expressions::Expression> operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<SymbolicType> { SymbolicType operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<SymbolicCanonical> { SymbolicCanonical operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<std::shared_ptr<RemoteObject>> { std::shared_ptr<RemoteObject> operator()(const SymbolicObject &obj) const; };

		inline void ValueGetter<void>::operator()(const SymbolicObject &obj) const
		{
			switch (obj.GetCatagory())
			{
				case SymbolicObject::Catagory::Unit:
					return;
				default:
					throw BadSymbolicCast("Object is not a \"Standard.unit\".");
			}
		}
	}

	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const std::array<T, L> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::Array)>, obj)
	{
	}

	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const T (&obj)[L]) :
		mVariant(std::in_place_index<size_t(Catagory::Array)>, obj)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::vector<T> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::List)>, obj)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::set<T> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::Set)>, obj)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::unordered_set<T> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::Set)>, obj)
	{
	}

	template <typename T>
	inline T SymbolicObject::Get() const
	{
		return detail::ValueGetter<T>()(*this);
	}
}
}
}

namespace std
{
	template <>
	struct hash<Unicorn::Core::Symbolic::SymbolicObject>
	{
		size_t operator()(const Unicorn::Core::Symbolic::SymbolicObject &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
