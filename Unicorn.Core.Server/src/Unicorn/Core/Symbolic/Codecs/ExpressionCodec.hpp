#ifndef Unicorn_Core_Symbolic_Codecs_ExpressionCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ExpressionCodec_hpp

#include "SymbolCodec.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	namespace detail
	{
		template <typename In>
		class ExpressionReadStream
		{
			private:
				In &mIn;
				const SymbolCodec *mSymbolCodec;
			public:
				ExpressionReadStream(const SymbolCodec *symbolCodec, In &in) :
					mIn(in),
					mSymbolCodec(mSymbolCodec)
				{
				}

				inline ExpressionReadStream &operator>>(char &out)
				{
					out = PrimitiveCodec<char, boost::endian::order::native>().Read<char>(mIn);
					return *this;
				}

				inline ExpressionReadStream &operator>>(SymbolRef &out)
				{
					out = mSymbolCodec->Read<SymbolRef>(out);
					return *this;
				}
		};

		class ExpressionWriteSizeStream
		{
			private:
				size_t &mSize;
				const SymbolCodec *mSymbolCodec;
			public:
				ExpressionWriteSizeStream(const SymbolCodec *symbolCodec, size_t &size) :
					mSize(size),
					mSymbolCodec(symbolCodec)
				{
				}

				inline ExpressionWriteSizeStream &operator<<(char obj)
				{
					++mSize;
					return *this;
				}

				inline ExpressionWriteSizeStream &operator<<(const SymbolRef &obj)
				{
					mSize += mSymbolBlob.GetWriteSize(in);
					return *this;
				}
		};

		template <typename Out>
		class ExpressionWriteStream
		{
			private:
				Out &mOut;
				const SymbolCodec *mSymbolCodec;
			public:
				ExpressionWriteStream(const SymbolCodec *symbolCodec, Out &out) :
					mOut(out),
					mSymbolCodec(symbolCodec)
				{
				}

				inline ExpressionWriteStream &operator<<(char obj)
				{
					PrimitiveCodec<char, boost::endian::order::native>().Write(obj, mOut);
					return *this;
				}

				inline ExpressionWriteStream &operator<<(const SymbolRef &obj)
				{
					mSymbolCodec.Write(obj, mOut);
					return *this;
				}
		};
	}

	class ExpressionCodec
	{
		private:
			SymbolCodec mSymbolCodec;
		public:
			constexpr ExpressionCodec(const SymbolCodec &symbolCodec) :
				mSymbolCodec(symbolCodec)
			{
			}

			constexpr ExpressionCodec(SymbolCodec &symbolCodec) :
				mSymbolCodec(std::move(symbolCodec))
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				return Expressions::Expression::deserialize(detail::ExpressionReadStream<In>(&mSymbolCodec, in));
			}

			size_t GetWriteSize(const Expressions::Expression &obj)
			{
				size_t result;

				detail::ExpressionWriteSizeStream(&mSymbolCodec, result) << obj;
				return result;
			}

			template <typename Object, typename Out>
			void Write(const Expressions::Expression &obj, Out &out)
			{
				detail::ExpressionWriteStream<Out>(&mSymbolCodec, out) << obj;
			}
	};
}
}
}
}

#endif
