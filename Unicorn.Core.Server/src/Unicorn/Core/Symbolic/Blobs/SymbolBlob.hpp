#ifndef Unicorn_Core_Symbolic_Blobs_SymbolBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_SymbolBlob_hpp

#include <vector>

#include "PrimitiveBlob.hpp"
#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/SymbolRef.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	class SymbolBlob
	{
		private:
			using Index = uint64_t;
			using IndexBlob = PrimitiveBlob<Index, boost::endian::order::native>;

			std::shared_ptr<Core::Context> mContext;
		public:
			SymbolBlob(const std::shared_ptr<Core::Context> &context) :
				mContext(context)
			{
			}

			template <typename U>
			U Read(const char *&data)
			{
				const auto index = IndexBlob().Read<Index>(data);
				return mContext->GetSymbol(index);
			}

			constexpr size_t GetWriteSize(const SymbolRef &obj)
			{
				return sizeof(IndexBlob().GetWriteSize(0));
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				const auto index = mContext->GetSymbolIndex(obj);
				IndexBlob().Write(index, out);
			}
	};
}
}
}
}

#endif
