#ifndef Unicorn_Core_Symbolic_SymbolicObject_hpp
#define Unicorn_Core_Symbolic_SymbolicObject_hpp

#include <set>
#include <unordered_set>
#include <variant>

#include <boost/container/map.hpp>
#include <boost/container/set.hpp>
#include <boost/container/vector.hpp>
#include <boost/endian/conversion.hpp>
#include <Unicorn/Core/Symbolic/SymbolicNamespace.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Symbol.hpp"
#include "SymbolicCanonical.hpp"
#include "SymbolicStruct.hpp"
#include "Exceptions/BadSymbolicCast.hpp"

// TODO: #include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
	class RemoteObject;

	namespace Symbolic
	{
		class SymbolicNamespace;

		namespace detail
		{
			template <typename T>
			struct ValueGetter;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder, typename RemoteObjectCodecT>
			class ObjectCodec;
		}

		class SymbolicObject
		{
			template <typename T>
			friend struct detail::ValueGetter;

			template <boost::endian::order EncodedOrder, typename RemoteObjectCodecT>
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
						Symbol,
						Utils::poly<Expressions::Expression>,
						SymbolicNamespace,
						SymbolicCanonical,
						std::shared_ptr<RemoteObject>
					>;

				// TODO: Make a conversion function from pretty Catagory to internal variant index.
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
					Namespace				= 0x0D,
					InstanceWithCanonical	= 0x0E,
					ReferencedTransient		= 0x0F,
				};

				template <typename T>
				struct PseudoArray
				{
					T Data;

					PseudoArray(T &&data) :
						Data(std::move(data))
					{
					}

					operator const T &() const
					{
						return Data;
					}

					operator T &()
					{
						return Data;
					}
				};

				Variant mVariant;

				template <typename T>
				SymbolicObject(const PseudoArray<std::vector<T>> &obj);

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
				SymbolicObject(SymbolicStruct &&obj);
				SymbolicObject(const Utils::Text::utf8 &obj);
				SymbolicObject(Symbol obj);
				SymbolicObject(const Expressions::Expression &obj);
				SymbolicObject(Utils::poly<Expressions::Expression> obj);
				SymbolicObject(const std::shared_ptr<Expressions::Expression> &obj);
				SymbolicObject(SymbolicNamespace &&obj);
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
				bool TryGet(T &out) const;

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
		// TODO: Move to "CppInterop.hpp".
		template <> struct ValueGetter<SymbolicObject> { const SymbolicObject &operator()(const SymbolicObject &obj) const; };

		template <typename T> struct ValueGetter { T operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<void> { void operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<bool> { bool operator()(const SymbolicObject &obj) const; };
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

		// TODO: Implement remaining.
		template <typename T> struct ValueGetter<std::set<T>> { std::set<T> operator()(const SymbolicObject &obj) const; };
		template <typename T> struct ValueGetter<std::unordered_set<T>> { std::unordered_set<T> operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<Utils::Text::utf8> { Utils::Text::utf8 operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<Symbol> { Symbol operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<Utils::poly<Expressions::Expression>> { Utils::poly<Expressions::Expression> operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<SymbolicNamespace> { SymbolicNamespace operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<SymbolicCanonical> { SymbolicCanonical operator()(const SymbolicObject &obj) const; };
		template <> struct ValueGetter<std::shared_ptr<RemoteObject>> { std::shared_ptr<RemoteObject> operator()(const SymbolicObject &obj) const; };
	}

	inline const SymbolicObject &detail::ValueGetter<SymbolicObject>::operator()(const SymbolicObject &obj) const
	{
		return obj;
	}

	template <typename T, size_t L>
	std::array<T, L> detail::ValueGetter<std::array<T, L>>::operator()(const SymbolicObject &obj) const
	{
		switch (obj.GetCatagory())
		{
			case SymbolicObject::Catagory::Array:
			{
				auto &objAsArray = obj.Get<SymbolicObject::Catagory::Array>();

				if (objAsArray.size() != L)
					throw BadSymbolicCast("Object is an \"Standard.array(object)(_L)\" for some _L not a \"Standard.array(object, " + std::to_string(L) + ")\".");
				else
					return std::array<T, L>(objAsArray.begin(), objAsArray.end());
			}
			default:
				throw BadSymbolicCast("Object is not a \"Standard.array(object)(" + std::to_string(L) + ")\".");
		}
	}

	template <typename T>
	std::vector<T> detail::ValueGetter<std::vector<T>>::operator()(const SymbolicObject &obj) const
	{
		switch (obj.GetCatagory())
		{
			case SymbolicObject::Catagory::Array:
			{
				auto objAsArray = obj.Get<SymbolicObject::Catagory::Array>();
				return std::vector<T>(objAsArray.begin(), objAsArray.end());
			}
			case SymbolicObject::Catagory::List:
			{
				auto objAsList = obj.Get<SymbolicObject::Catagory::List>();
				return std::vector<T>(objAsList.begin(), objAsList.end());
			}
			default:
				throw BadSymbolicCast("Object is not a \"Standard.list(object)\".");
		}
	}

	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const std::array<T, L> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::Array)>, boost::container::vector<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const T (&obj)[L]) :
		mVariant(std::in_place_index<size_t(Catagory::Array)>, boost::container::vector<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const PseudoArray<std::vector<T>> &obj) :
		mVariant
		(
			std::in_place_index<size_t(Catagory::Array)>,
			boost::container::vector<SymbolicObject>
			(
				static_cast<const std::vector<T> &>(obj).begin(),
				static_cast<const std::vector<T> &>(obj).end()
			)
		)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::vector<T> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::List)>, boost::container::vector<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::set<T> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::Set)>, boost::container::set<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::unordered_set<T> &obj) :
		mVariant(std::in_place_index<size_t(Catagory::Set)>, boost::container::set<SymbolicObject>(obj.begin(), obj.end()))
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
