#ifndef Unicorn_Core_Symbolic_Codecs_UniqueCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_UniqueCodec_hpp

#include "RemoteReferenceCodec.hpp"
#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/Function.hpp"
#include "Unicorn/Core/Symbolic/Procedure.hpp"

namespace Unicorn
{
namespace Core
{
	namespace Symbolic
	{
		namespace detail
		{
			class NamespaceImpl;
			class FunctionImpl;
			class ProcedureImpl;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder = boost::endian::order::native>
			class UniqueCodec
			{
				private:
					using InternalCodec = RemoteReferenceCodec<EncodedOrder>;

					Namespace ReadNamespace(RemoteReference ref) const;
					Function ReadFunction(RemoteReference ref) const;
					Procedure ReadProcedure(RemoteReference ref) const;

					RemoteReference WriteNamespace(const Namespace &namespace_) const;
					RemoteReference WriteFunction(const Function &function) const;
					RemoteReference WriteProcedure(const Procedure &procedure) const;
				public:
					constexpr UniqueCodec() = default;

					template <typename U, typename In>
					auto Read(In &in) const ->
						decltype(U(std::declval<Namespace>()))
					{
						auto ref = InternalCodec().template Read<RemoteReference>(in);

						return U(ReadNamespace(ref));
					}

					template <typename U, typename In>
					auto Read(In &in) const ->
						decltype(U(std::declval<Function>()))
					{
						auto ref = InternalCodec().template Read<RemoteReference>(in);

						return U(ReadFunction(ref));
					}

					template <typename U, typename In>
					auto Read(In &in) const ->
						decltype(U(std::declval<Procedure>()))
					{
						auto ref = InternalCodec().template Read<RemoteReference>(in);

						return U(ReadProcedure(ref));
					}

					static constexpr size_t GetWriteSize()
					{
						return InternalCodec::GetWriteSize();
					}

					constexpr size_t GetWriteSize(const Namespace &obj) const
					{
						return GetWriteSize();
					}

					constexpr size_t GetWriteSize(const Function &obj) const
					{
						return GetWriteSize();
					}

					constexpr size_t GetWriteSize(const Procedure &obj) const
					{
						return GetWriteSize();
					}

					template <typename Out>
					void Write(const Namespace &obj, Out &out) const
					{
						InternalCodec().Write(WriteNamespace(obj), out);
					}

					template <typename Out>
					void Write(const Function &obj, Out &out) const
					{
						InternalCodec().Write(WriteFunction(obj), out);
					}

					template <typename Out>
					void Write(const Procedure &obj, Out &out) const
					{
						InternalCodec().Write(WriteProcedure(obj), out);
					}
			};

			extern template class UniqueCodec<boost::endian::order::big>;
			extern template class UniqueCodec<boost::endian::order::little>;
		}
}
}
}

#endif
