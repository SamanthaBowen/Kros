#ifndef Unicorn_Core_Symbolic_Codecs_StructCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_StructCodec_hpp

#include <boost/endian/conversion.hpp>

#include "SymbolCodec.hpp"
#include "ObjectCodec.hpp"
#include "TupleCodec.hpp"
#include "ListCodec.hpp"
#include "Unicorn/Core/Symbolic/SymbolicStruct.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <boost::endian::order EncodedOrder, typename LengthCodec = PrimitiveCodec<size_t, EncodedOrder>>
	class StructCodec
	{
		private:
			ListCodec<TupleCodec<SymbolCodec<EncodedOrder>, ObjectCodec<EncodedOrder>>, LengthCodec> mInternalCodec;
		public:
			StructCodec(const SymbolCodec<EncodedOrder> &symbolCodec, const ObjectCodec<EncodedOrder> &objectCodec) :
				mInternalCodec(TupleCodec<SymbolCodec<EncodedOrder>, ObjectCodec<EncodedOrder>>(symbolCodec, objectCodec))
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				return U(SymbolicStruct(mInternalCodec.template Read<decltype(std::declval<SymbolicStruct>().Members)>(in)));
			}

			template <typename U>
			constexpr size_t GetWriteSize(const U &obj) const
			{
				return mInternalCodec.GetWriteSize(SymbolicStruct(obj).Members);
			}

			template <typename U, typename Out>
			void Write(const U &obj, Out &out) const
			{
				return mInternalCodec.Write(SymbolicStruct(obj).Members, out);
			}
	};
}
}
}
}

#endif
