#ifndef Unicorn_Core_Symbolic_Blobs_ArrayBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_ArrayBlob_hpp

#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	namespace detail
	{
		class ReadStream
		{
			private:
				char *&mData;
			public:
				ReadStream(char *&data) :
					mData(data)
				{
				}

				inline ReadStream &operator>>(char &out)
				{
					out = *(mData++);
					return *this;
				}
		};
	}

	class ExpressionBlob
	{
		public:
			template <typename U>
			U Read(char *&data)
			{
				return Expressions::Expression::deserialize(detail::ReadStream(data));
			}

			template <typename Object>
			constexpr size_t GetWriteSize(const Object &obj)
			{

			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{

			}
	};
}
}
}
}

#endif
