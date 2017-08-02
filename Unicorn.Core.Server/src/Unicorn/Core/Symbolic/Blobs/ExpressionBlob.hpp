#ifndef Unicorn_Core_Symbolic_Blobs_ExpressionBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_ExpressionBlob_hpp

#include <vector>

#include "PrimitiveBlob.hpp"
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
		template <typename SymbolBlob>
		class ExpressionReadStream
		{
			private:
				char *&mData;
				SymbolBlob mSymbolBlob;
			public:
				ExpressionReadStream(const SymbolBlob &symbolBlob, char *&data) :
					mData(data),
					mSymbolBlob(symbolBlob)
				{
				}

				inline ExpressionReadStream &operator>>(char &out)
				{
					out = *(mData++);
					return *this;
				}

				inline ExpressionReadStream &operator>>(std::shared_ptr<Symbol> &out)
				{
					out = mSymbolBlob.template Read<std::shared_ptr<Symbol>>(out);
					return *this;
				}
		};

		template <typename SymbolBlob>
		class ExpressionWriteSizeStream
		{
			private:
				size_t &mSize;
				SymbolBlob mSymbolBlob;
			public:
				ExpressionWriteSizeStream(const SymbolBlob &symbolBlob, size_t &size) :
					mSize(size),
					mSymbolBlob(symbolBlob)
				{
				}

				inline ExpressionWriteSizeStream &operator<<(char in)
				{
					++mSize;
					return *this;
				}

				inline ExpressionWriteSizeStream &operator<<(const std::shared_ptr<Symbol> &in)
				{
					mSize += mSymbolBlob.GetWriteSize(in);
					return *this;
				}
		};

		template <typename SymbolBlob, typename Out>
		class ExpressionWriteStream
		{
			private:
				Out &mOut;
				SymbolBlob mSymbolBlob;
			public:
				ExpressionWriteStream(const SymbolBlob &symbolBlob, std::vector<char> &out) :
					mOut(out),
					mSymbolBlob(symbolBlob)
				{
				}

				inline ExpressionWriteStream &operator<<(char in)
				{
					Blobs::PrimitiveBlob<char, boost::endian::order::native>().Write(in, mOut);
					return *this;
				}

				inline ExpressionWriteStream &operator<<(const std::shared_ptr<Symbol> &in)
				{
					mSymbolBlob.Write(in, mOut);
					return *this;
				}
		};
	}

	template <typename SymbolBlob>
	class ExpressionBlob
	{
		private:
			SymbolBlob mSymbolBlob;
		public:
			ExpressionBlob(const SymbolBlob &symbolBlob) :
				mSymbolBlob(symbolBlob)
			{
			}

			template <typename U>
			U Read(char *&data)
			{
				return Expressions::Expression::deserialize(detail::ExpressionReadStream<SymbolBlob>(data));
			}

			size_t GetWriteSize(const Expressions::Expression &obj)
			{
				size_t result;

				detail::ExpressionWriteSizeStream<SymbolBlob>(mSymbolBlob, result) << obj;
				return result;
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				detail::ExpressionWriteStream<SymbolBlob, Out>(mSymbolBlob, out) << obj;
			}
	};
}
}
}
}

#endif
