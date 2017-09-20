#ifndef Unicorn_Core_Symbolic_SymbolicObject_hpp
#define Unicorn_Core_Symbolic_SymbolicObject_hpp

#include <set>
#include <unordered_set>
#include <variant>

#include <boost/container/map.hpp>
#include <boost/container/set.hpp>
#include <boost/container/vector.hpp>
#include <Unicorn/Core/Symbolic/SymbolicCanonical.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include "SymbolRef.hpp"
#include "SymbolicType.hpp"
#include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	namespace detail
	{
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

		template <Catagory C>
		struct VariantElement;

		template <> struct VariantElement<Catagory::Null> { using type = std::nullptr_t; };
		template <> struct VariantElement<Catagory::Unit> { using type = std::monostate; };

		template <Catagory C>
		using VariantElement_t = typename VariantElement<C>::type;
	}

	class SymbolicObject
	{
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
					boost::container::map<SymbolRef, SymbolicObject>,
					Utils::Text::utf8,
					SymbolRef,
					Utils::poly<Expressions::Expression>,
					SymbolicType,
					SymbolicCanonical,
					std::shared_ptr<RemoteObject>
				>;

			Variant mVariant;

			constexpr detail::Catagory Index() const
			{
				return detail::Catagory(mVariant.index());
			}

			template <detail::Catagory C>
			constexpr auto Get() const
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
			SymbolicObject(int64_t obj);
			SymbolicObject(uint64_t obj);
			SymbolicObject(double obj);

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

			bool operator==(const SymbolicObject &rhs) const;
			bool operator!=(const SymbolicObject &rhs) const;
			bool operator<(const SymbolicObject &rhs) const;
			bool operator>(const SymbolicObject &rhs) const;
			bool operator<=(const SymbolicObject &rhs) const;
			bool operator>=(const SymbolicObject &rhs) const;

			size_t hash_code() const;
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
	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const std::array<T, L> &obj) :
		mVariant(std::in_place_index<size_t(detail::Catagory::Array)>, obj)
	{
	}

	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const T (&obj)[L]) :
		mVariant(std::in_place_index<size_t(detail::Catagory::Array)>, obj)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::vector<T> &obj) :
		mVariant(std::in_place_index<size_t(detail::Catagory::List)>, obj)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::set<T> &obj) :
		mVariant(std::in_place_index<size_t(detail::Catagory::Set)>, obj)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::unordered_set<T> &obj) :
		mVariant(std::in_place_index<size_t(detail::Catagory::Set)>, obj)
	{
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
