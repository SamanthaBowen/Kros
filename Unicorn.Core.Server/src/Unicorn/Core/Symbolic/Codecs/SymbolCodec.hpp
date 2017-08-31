#ifndef Unicorn_Core_Symbolic_Codecs_SymbolCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_SymbolCodec_hpp

#include "PrimitiveCodec.hpp"
#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/SymbolRef.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class SymbolCodec
	{
		private:
			using Index = uint64_t;
			using IndexCodec = PrimitiveCodec<Index, boost::endian::order::native>;

			std::shared_ptr<Core::Context> mContext;
		public:
			SymbolCodec(const std::shared_ptr<Core::Context> &context) :
				mContext(context)
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				const auto index = IndexCodec().Read<Index>(data);
				return mContext->GetSymbol(index);
			}

			static constexpr size_t GetWriteSize() const
			{
				return IndexCodec::GetWriteSize();
			}

			constexpr size_t GetWriteSize(const SymbolRef &obj) const
			{
				return GetWriteSize();
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out) const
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
