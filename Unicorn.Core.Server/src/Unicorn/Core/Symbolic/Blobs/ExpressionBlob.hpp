#ifndef Unicorn_Core_Symbolic_Blobs_ExpressionBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_ExpressionBlob_hpp

#include <vector>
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
		class ExpressionReadStream
		{
			private:
				char *&mData;
			public:
				ExpressionReadStream(char *&data) :
					mData(data)
				{
				}

				inline ExpressionReadStream &operator>>(char &out)
				{
					out = *(mData++);
					return *this;
				}

				inline ExpressionReadStream &operator>>(std::shared_ptr<Symbol> &out)
				{
					// TODO: Implement.
				}
		};

		class ExpressionWriteStream
		{
			private:
				std::vector<char> &mOut;
			public:
				ExpressionWriteStream(std::vector<char> &out) :
					mOut(out)
				{
				}

				inline WriteStream &operator<<(char in)
				{
					mOut.push_back(in);
					return *this;
				}

				inline ExpressionWriteStream &operator<<(const std::shared_ptr<Symbol> &in)
				{
					// TODO: Implement.
				}
		};
	}

	class ExpressionBlob
	{
		public:
			template <typename U>
			U Read(char *&data)
			{
				return Expressions::Expression::deserialize(detail::ExpressionReadStream(data));
			}

			size_t GetWriteSize(const Expressions::Expression &obj)
			{
				return obj.GetWriteSize();
			}

			template <typename Object>
			void Write(const Object &obj, std::vector<char> &out)
			{
				detail::ExpressionWriteStream(out) << obj;
			}
	};
}
}
}
}

#endif
