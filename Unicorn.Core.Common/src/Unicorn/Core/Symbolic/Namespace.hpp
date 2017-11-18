#ifndef Unicorn_Core_Symbolic_Namespace_hpp
#define Unicorn_Core_Symbolic_Namespace_hpp

#include <memory>
#include <boost/endian/conversion.hpp>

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
		namespace detail
		{
			class NamespaceImpl;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder>
			class UniqueCodec;
		}

		class Namespace
		{
			friend class Core::Context;
			friend class detail::NamespaceImpl;

			template <boost::endian::order EncodedOrder>
			friend class Codecs::UniqueCodec;

			public:
				static Namespace GetRootNamespace();

				Namespace();

				// Implicit Conversions
				Namespace(const std::type_info &typeInfo);
				Namespace(std::type_index typeIndex);

				bool operator==(const Namespace &rhs) const;
				bool operator!=(const Namespace &rhs) const;
				bool operator<(const Namespace &rhs) const;
				bool operator>(const Namespace &rhs) const;
				bool operator<=(const Namespace &rhs) const;
				bool operator>=(const Namespace &rhs) const;

				size_t hash_code() const;
				Utils::Text::utf8 to_string() const;

				RemoteReference GetRemoteReference() const;
				// TODO: std::optional<Utils::poly<Expression>> GetUniqueExpression() const;
			private:
				static std::unordered_map<std::type_index, std::unique_ptr<Expressions::Expression>(*)()> sMappingFunctions;

				static std::unique_ptr<Expressions::Expression> Express(std::type_index typeIndex);

				std::shared_ptr<detail::NamespaceImpl> mImpl;

				Namespace(std::shared_ptr<detail::NamespaceImpl> &&impl);
		};

		inline Namespace::Namespace() :
			mImpl(nullptr)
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
