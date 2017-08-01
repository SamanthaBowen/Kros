#ifndef Unicorn_Core_Symbolic_Blobs_SymbolBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_SymbolBlob_hpp

#include <vector>

#include "PrimitiveBlob.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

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
		public:
			template <typename U>
			U Read(char *&data)
			{
				// TODO: Implement
			}

			constexpr size_t GetWriteSize(const std::shared_ptr<Symbol> &obj)
			{
				return sizeof(PrimitiveBlob<uintptr_t, boost::endian::order::native>().GetWriteSize(0));
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				// TODO: Implement
			}
	};
}
}
}
}

#endif
