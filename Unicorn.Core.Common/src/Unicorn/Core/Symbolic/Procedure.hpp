#ifndef Unicorn_Core_Symbolic_Procedure_hpp
#define Unicorn_Core_Symbolic_Procedure_hpp

#include <memory>
#include <boost/endian/conversion.hpp>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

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
			class ProcedureImpl;
			class RemoteProcedureImpl;

			template <typename>
			struct ValueTryGetter;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder>
			class UniqueCodec;
		}

		class Procedure
		{
			friend class Core::Context;
			friend class Symbolic::SymbolicObject;
			friend class detail::ProcedureImpl;
			friend class detail::RemoteProcedureImpl;

			template <typename>
			friend struct detail::ValueTryGetter;

			template <boost::endian::order EncodedOrder>
			friend class Codecs::UniqueCodec;

			public:
				Procedure() = default;
				Procedure(const Procedure &obj) = default;
				Procedure(Procedure &&obj) = default;

				explicit Procedure(std::function<SymbolicObject()> procedure);

				// Implicit Conversions
				// TODO: template <typename R> Procedure(R (&func)());

				bool operator==(const Procedure &rhs) const;
				bool operator!=(const Procedure &rhs) const;
				bool operator<(const Procedure &rhs) const;
				bool operator>(const Procedure &rhs) const;
				bool operator<=(const Procedure &rhs) const;
				bool operator>=(const Procedure &rhs) const;

				Procedure &operator =(const Procedure &rhs) = default;
				Procedure &operator =(Procedure &&rhs) = default;

				size_t hash_code() const;
				Utils::Text::utf8 to_string() const;

				RemoteReference GetRemoteReference() const;

				SymbolicObject operator()() const;
			private:
				std::shared_ptr<detail::ProcedureImpl> mImpl;

				Procedure(const std::shared_ptr<detail::ProcedureImpl> &impl);
				Procedure(std::shared_ptr<detail::ProcedureImpl> &&impl);
		};

		inline Procedure::Procedure(const std::shared_ptr<detail::ProcedureImpl> &impl) :
			mImpl(impl)
		{
		}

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

#include "detail/SymbolicObject.hpp"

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
