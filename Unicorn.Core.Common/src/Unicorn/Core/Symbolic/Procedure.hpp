#ifndef Unicorn_Core_Symbolic_Procedure_hpp
#define Unicorn_Core_Symbolic_Procedure_hpp

#include <memory>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
		class Procedure;
	}

	namespace CurrentContext
	{
		Symbolic::Procedure GetProcedure(uint64_t index);
		uint64_t GetProcedureIndex(const Symbolic::Procedure &procedure);
	}

	namespace Symbolic
	{
		namespace detail
		{
			class ProcedureImpl;
		}

		class Procedure
		{
			friend class Core::Context;
			friend Procedure CurrentContext::GetProcedure(uint64_t index);
			friend uint64_t CurrentContext::GetProcedureIndex(const Procedure &procedure);

			public:
				// Implicit Conversions
				// TODO: template <typename R> Procedure(R (&func)());

				bool operator==(const Procedure &rhs) const;
				bool operator!=(const Procedure &rhs) const;
				bool operator<(const Procedure &rhs) const;
				bool operator>(const Procedure &rhs) const;
				bool operator<=(const Procedure &rhs) const;
				bool operator>=(const Procedure &rhs) const;

				size_t hash_code() const;
				Utils::Text::utf8 to_string() const;
			private:
				std::shared_ptr<detail::ProcedureImpl> mImpl;

				Procedure(std::shared_ptr<detail::ProcedureImpl> &&impl);
		};

		inline Procedure::Procedure(std::shared_ptr<detail::ProcedureImpl> &&impl) :
			mImpl(std::move(impl))
		{
		}

		inline bool Procedure::operator==(const Procedure &rhs) const
		{
			return mImpl == rhs.mImpl;
		}

		inline bool Procedure::operator!=(const Procedure &rhs) const
		{
			return mImpl != rhs.mImpl;
		}

		inline bool Procedure::operator<(const Procedure &rhs) const
		{
			return mImpl < rhs.mImpl;
		}

		inline bool Procedure::operator>(const Procedure &rhs) const
		{
			return mImpl > rhs.mImpl;
		}

		inline bool Procedure::operator<=(const Procedure &rhs) const
		{
			return mImpl <= rhs.mImpl;
		}

		inline bool Procedure::operator>=(const Procedure &rhs) const
		{
			return mImpl >= rhs.mImpl;
		}

		inline size_t Procedure::hash_code() const
		{
			return Utils::combined_hash(mImpl);
		}
	}
}
}

namespace std
{
	template <>
	struct hash<Unicorn::Core::Symbolic::Procedure>
	{
		size_t operator()(const Unicorn::Core::Symbolic::Procedure &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
