#ifndef Unicorn_Core_Symbolic_Codecs_SymbolCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_SymbolCodec_hpp

#include "PrimitiveCodec.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

// #include "Unicorn/Core/Context.hpp"

namespace Unicorn
{
namespace Core
{
	namespace CurrentContext
	{
		Symbolic::Symbol GetSymbol(uint64_t index);
		uint64_t GetSymbolIndex(Symbolic::Symbol symbol);
	}

	namespace Symbolic
	{
	namespace Codecs
	{
		template <boost::endian::order EncodedOrder = boost::endian::order::native>
		class SymbolCodec
		{
			private:
				using Index = uint64_t;
				using IndexCodec = PrimitiveCodec<Index, EncodedOrder>;
			public:
				constexpr SymbolCodec() = default;

				template <typename U, typename In>
				auto Read(In &in) const ->
					decltype(U(std::declval<Symbol>()))
				{
					const auto index = IndexCodec().template Read<Index>(in);
					return U(CurrentContext::GetSymbol(index));
				}

				static constexpr size_t GetWriteSize()
				{
					return IndexCodec::GetWriteSize();
				}

				constexpr size_t GetWriteSize(const Symbol &obj) const
				{
					return GetWriteSize();
				}

				template <typename Out>
				void Write(const Symbol &obj, Out &out) const
				{
					const auto index = CurrentContext::GetSymbolIndex(obj);
					IndexCodec().Write(index, out);
				}
		};
	}
}
}
}

#endif
