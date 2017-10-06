#ifndef Unicorn_Core_Symbolic_Codecs_SymbolCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_SymbolCodec_hpp

#include "PrimitiveCodec.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

// #include "Unicorn/Core/Context.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
	namespace Codecs
	{
		template <boost::endian::order EncodedOrder = boost::endian::order::native, typename ContextT = Core::Context>
		class SymbolCodec
		{
			private:
				using Index = uint64_t;
				using IndexCodec = PrimitiveCodec<Index, EncodedOrder>;

				std::shared_ptr<ContextT> mContext;
			public:
				SymbolCodec(const std::shared_ptr<ContextT> &context) :
					mContext(context)
				{
				}

				template <typename U, typename In>
				auto Read(In &in) const ->
					decltype(U(std::declval<Symbol>()))
				{
					const auto index = IndexCodec().template Read<Index>(in);
					return U(mContext->GetSymbol(index));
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
					const auto index = mContext->GetSymbolIndex(obj);
					IndexCodec().Write(index, out);
				}
		};
	}
}
}
}

#endif
