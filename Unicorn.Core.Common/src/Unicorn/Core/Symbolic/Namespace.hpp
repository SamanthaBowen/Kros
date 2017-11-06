#ifndef Unicorn_Core_Symbolic_Namespace_hpp
#define Unicorn_Core_Symbolic_Namespace_hpp

#include <memory>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
		class Namespace;
	}

	namespace CurrentContext
	{
		Symbolic::Namespace GetNamespace(uint64_t index);
		uint64_t GetNamespaceIndex(const Symbolic::Namespace &namespace_);
	}

	namespace Symbolic
	{
		namespace detail
		{
			class NamespaceImpl;
		}

		class Namespace
		{
			friend class Core::Context;
			friend Namespace CurrentContext::GetNamespace(uint64_t index);
			friend uint64_t CurrentContext::GetNamespaceIndex(const Namespace &namespace_);

			public:
				static constexpr uint64_t RootNamespaceIndex = 0;

				static Namespace GetRootNamespace();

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

				// TODO: std::optional<Utils::poly<Expression>> GetUniqueExpression() const;
			private:
				static std::unordered_map<std::type_index, std::unique_ptr<Expressions::Expression>(*)()> sMappingFunctions;

				static std::unique_ptr<Expressions::Expression> Express(std::type_index typeIndex);

				std::shared_ptr<detail::NamespaceImpl> mImpl;

				Namespace(std::shared_ptr<detail::NamespaceImpl> &&impl);
		};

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
