#ifndef Unicorn_Core_Symbolic_detail_SymbolicObject_hpp
#define Unicorn_Core_Symbolic_detail_SymbolicObject_hpp

#include <set>
#include <unordered_set>
#include <variant>

#include <boost/container/map.hpp>
#include <boost/container/set.hpp>
#include <boost/container/vector.hpp>
#include <boost/endian/conversion.hpp>
#include <Unicorn/Core/Symbolic/Namespace.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "SymbolicCanonical.hpp"
#include "SymbolicStruct.hpp"
#include "../Symbol.hpp"
#include "../Namespace.hpp"
#include "../Function.hpp"
#include "../Procedure.hpp"
#include "../Exceptions/BadSymbolicCast.hpp"

// TODO: #include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
	class RemoteObject;

	namespace Symbolic
	{
		class Namespace;

		namespace detail
		{
			template <typename T> struct ValueTryGetter;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder, typename RemoteObjectCodecT>
			class ObjectCodec;
		}

		class SymbolicObject
		{
			template <typename T>
			friend struct detail::ValueTryGetter;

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
						Namespace,
						Function,
						Procedure,
						SymbolicCanonical,
						std::shared_ptr<RemoteObject>
					>;

				// TODO: Make a conversion function from pretty Category to internal variant index.
				enum class Category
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
					Function				= 0x0E,
					Procedure				= 0x0F,
					InstanceWithCanonical	= 0x10,
					ReferencedTransient		= 0x11,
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

				constexpr Category GetCatagory() const
				{
					return Category(mVariant.index());
				}

				template <Category C>
				constexpr const auto &Get() const
				{
					return std::get<size_t(C)>(mVariant);
				}
			public:
				SymbolicObject();
				SymbolicObject(const SymbolicObject &obj);
				SymbolicObject(SymbolicObject &&obj);

				// Implicit Conversions
				SymbolicObject(const std::nullptr_t &obj);
				SymbolicObject(const std::monostate &obj);
				SymbolicObject(bool obj);
				SymbolicObject(int64_t obj);
				SymbolicObject(uint64_t obj);
				SymbolicObject(double obj);
				SymbolicObject(SymbolicStruct &&obj);
				SymbolicObject(const Utils::Text::utf8 &obj);
				SymbolicObject(Symbol obj);
				SymbolicObject(const Expressions::Expression &obj);
				SymbolicObject(Utils::poly<Expressions::Expression> obj);
				SymbolicObject(const std::shared_ptr<Expressions::Expression> &obj);
				SymbolicObject(const Namespace &obj);
				SymbolicObject(const Function &obj);
				SymbolicObject(const Procedure &obj);
				SymbolicObject(Namespace &&obj);
				SymbolicObject(Function &&obj);
				SymbolicObject(Procedure &&obj);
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

				template <typename T>
				SymbolicObject(T obj);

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
