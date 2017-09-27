#ifndef Unicorn_Core_Symbolic_Codecs_StructCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_StructCodec_hpp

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
	class StructCodec
	{
		private:
			ListCodec<TupleCodec<SymbolCodec, ObjectCodec>> mInternalCodec;
		public:
			StructCodec(const SymbolCodec &symbolCodec, const ObjectCodec &objectCodec) :
				mInternalCodec(TupleCodec<SymbolCodec, ObjectCodec>(symbolCodec, objectCodec))
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				return U(SymbolicStruct(mInternalCodec.Read<decltype(std::declval<SymbolicStruct>().Members)>(in)));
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
