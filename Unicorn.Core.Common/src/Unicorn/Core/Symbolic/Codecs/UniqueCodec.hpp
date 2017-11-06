#ifndef Unicorn_Core_Symbolic_Codecs_UniqueCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_UniqueCodec_hpp

#include "PrimitiveCodec.hpp"
#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/Function.hpp"
#include "Unicorn/Core/Symbolic/Procedure.hpp"

namespace Unicorn
{
namespace Core
{
	namespace CurrentContext
	{
		Symbolic::Namespace GetNamespace(uint64_t index);
		Symbolic::Function GetFunction(uint64_t index);
		Symbolic::Procedure GetProcedure(uint64_t index);
		uint64_t GetNamespaceIndex(const Symbolic::Namespace &namespace_);
		uint64_t GetFunctionIndex(const Symbolic::Function &function);
		uint64_t GetProcedureIndex(const Symbolic::Procedure &procedure);
	}

	namespace Symbolic
	{
	namespace Codecs
	{
		template <boost::endian::order EncodedOrder = boost::endian::order::native>
		class UniqueCodec
		{
			private:
				using Index = uint64_t;
				using IndexCodec = PrimitiveCodec<Index, EncodedOrder>;
			public:
				constexpr UniqueCodec() = default;

				template <typename U, typename In>
				auto Read(In &in) const ->
					decltype(U(std::declval<Namespace>()))
				{
					const auto index = IndexCodec().template Read<Index>(in);
					return U(CurrentContext::GetNamespace(index));
				}

				template <typename U, typename In>
				auto Read(In &in) const ->
					decltype(U(std::declval<Function>()))
				{
					const auto index = IndexCodec().template Read<Index>(in);
					return U(CurrentContext::GetFunction(index));
				}

				template <typename U, typename In>
				auto Read(In &in) const ->
					decltype(U(std::declval<Procedure>()))
				{
					const auto index = IndexCodec().template Read<Index>(in);
					return U(CurrentContext::GetProcedure(index));
				}

				static constexpr size_t GetWriteSize()
				{
					return IndexCodec::GetWriteSize();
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
					const auto index = CurrentContext::GetNamespaceIndex(obj);
					IndexCodec().Write(index, out);
				}

				template <typename Out>
				void Write(const Function &obj, Out &out) const
				{
					const auto index = CurrentContext::GetFunctionIndex(obj);
					IndexCodec().Write(index, out);
				}

				template <typename Out>
				void Write(const Procedure &obj, Out &out) const
				{
					const auto index = CurrentContext::GetProcedureIndex(obj);
					IndexCodec().Write(index, out);
				}
		};
	}
}
}
}

#endif
