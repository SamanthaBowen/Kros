#ifndef Unicorn_Core_Symbolic_Namespace_hpp
#define Unicorn_Core_Symbolic_Namespace_hpp

#include <memory>
#include <boost/endian/conversion.hpp>

#include <Unicorn/Utils/poly_any.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Expressions/Expression.hpp"
#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
		class SymbolicObject;

		namespace detail
		{
			class NamespaceImpl;

			template <typename>
			struct ValueTryGetter;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder>
			class UniqueCodec;
		}

		class Namespace
		{
			friend class Core::Context;
			friend class Symbolic::SymbolicObject;
			friend class detail::NamespaceImpl;

			template <typename>
			friend struct detail::ValueTryGetter;

			template <boost::endian::order EncodedOrder>
			friend class Codecs::UniqueCodec;

			public:
				static Namespace GetRootNamespace();

				Namespace() = default;
				Namespace(const Namespace &obj) = default;
				Namespace(Namespace &&obj) = default;

				explicit Namespace(const Expressions::Expression &identifier);

				// Implicit Conversions
				Namespace(const std::type_info &typeInfo);
				Namespace(std::type_index typeIndex);

				bool operator==(const Namespace &rhs) const;
				bool operator!=(const Namespace &rhs) const;
				bool operator<(const Namespace &rhs) const;
				bool operator>(const Namespace &rhs) const;
				bool operator<=(const Namespace &rhs) const;
				bool operator>=(const Namespace &rhs) const;

				Namespace &operator =(const Namespace &rhs) = default;
				Namespace &operator =(Namespace &&rhs) = default;

				size_t hash_code() const;
				Utils::Text::utf8 to_string() const;

				RemoteReference GetRemoteReference() const;
				Utils::poly_any<Expressions::Expression> GetIdentifier() const;
			private:
				static std::unordered_map<std::type_index, std::unique_ptr<Expressions::Expression>(*)()> sMappingFunctions;

				static std::unique_ptr<Expressions::Expression> Express(std::type_index typeIndex);

				std::shared_ptr<detail::NamespaceImpl> mImpl;

				Namespace(const std::shared_ptr<detail::NamespaceImpl> &impl);
				Namespace(std::shared_ptr<detail::NamespaceImpl> &&impl);
		};

		inline Namespace::Namespace(const std::shared_ptr<detail::NamespaceImpl> &impl) :
			mImpl(impl)
		{
		}

		inline Namespace::Namespace(std::shared_ptr<detail::NamespaceImpl> &&impl) :
			mImpl(std::move(impl))
		{
		}

		inline Namespace::Namespace(const std::type_info &typeInfo) :
			Namespace(std::type_index(typeInfo))
		{
		}

		// TODO: Compare value of Impls rather than shared_ptrs?

		inline bool Namespace::operator==(const Namespace &rhs) const
		{
			return mImpl == rhs.mImpl;
		}

		inline bool Namespace::operator!=(const Namespace &rhs) const
		{
			return mImpl != rhs.mImpl;
		}

		inline bool Namespace::operator<(const Namespace &rhs) const
		{
			return mImpl < rhs.mImpl;
		}

		inline bool Namespace::operator>(const Namespace &rhs) const
		{
			return mImpl > rhs.mImpl;
		}

		inline bool Namespace::operator<=(const Namespace &rhs) const
		{
			return mImpl <= rhs.mImpl;
		}

		inline bool Namespace::operator>=(const Namespace &rhs) const
		{
			return mImpl >= rhs.mImpl;
		}

		inline size_t Namespace::hash_code() const
		{
			return Utils::combined_hash(mImpl);
		}
	}
}
}

namespace std
{
	template <>
	struct hash<Unicorn::Core::Symbolic::Namespace>
	{
		size_t operator()(const Unicorn::Core::Symbolic::Namespace &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
