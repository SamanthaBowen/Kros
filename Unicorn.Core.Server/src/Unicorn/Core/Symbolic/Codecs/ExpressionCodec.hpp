#ifndef Unicorn_Core_Symbolic_Codecs_ExpressionCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ExpressionCodec_hpp

#include "RemoteReferenceCodec.hpp"
#include "SymbolCodec.hpp"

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
					mSymbolCodec(symbolCodec)
				{
				}

				inline ExpressionReadStream &operator>>(char &out)
				{
					out = PrimitiveCodec<char, boost::endian::order::native>().Read<char>(mIn);
					return *this;
				}

				inline ExpressionReadStream &operator>>(Expressions::Expression::ExpressionType &out)
				{
					out = PrimitiveCodec<char, boost::endian::order::native>().Read<Expressions::Expression::ExpressionType>(mIn);
					return *this;
				}

				inline ExpressionReadStream &operator>>(SymbolRef &out)
				{
					out = mSymbolCodec->Read<SymbolRef>(mIn);
					return *this;
				}

				inline ExpressionReadStream &operator>>(RemoteReference &out)
				{
					out = RemoteReferenceCodec().Read<RemoteReference>(mIn);
					return *this;
				}
		};

		class ExpressionWriteSizeStream
		{
			private:
				size_t *mSize;
				const SymbolCodec *mSymbolCodec;
			public:
				ExpressionWriteSizeStream(const SymbolCodec *symbolCodec, size_t *size) :
					mSize(size),
					mSymbolCodec(symbolCodec)
				{
				}

				inline constexpr ExpressionWriteSizeStream &operator<<(char obj)
				{
					++(*mSize);
					return *this;
				}

				inline constexpr ExpressionWriteSizeStream &operator<<(Expressions::Expression::ExpressionType obj)
				{
					++(*mSize);
					return *this;
				}

				inline ExpressionWriteSizeStream &operator<<(const SymbolRef &obj)
				{
					(*mSize) += mSymbolCodec->GetWriteSize(obj);
					return *this;
				}

				inline constexpr ExpressionWriteSizeStream &operator<<(RemoteReference obj)
				{
					(*mSize) += RemoteReferenceCodec().GetWriteSize(obj);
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

				inline ExpressionWriteStream &operator<<(Expressions::Expression::ExpressionType obj)
				{
					PrimitiveCodec<char, boost::endian::order::native>().Write(obj, mOut);
					return *this;
				}

				inline ExpressionWriteStream &operator<<(const SymbolRef &obj)
				{
					mSymbolCodec->Write(obj, mOut);
					return *this;
				}

				inline ExpressionWriteStream &operator<<(RemoteReference obj)
				{
					RemoteReferenceCodec().Write(obj, mOut);
					return *this;
				}
		};
	}

	class ExpressionCodec
	{
		private:
			SymbolCodec mSymbolCodec;
		public:
			ExpressionCodec(const SymbolCodec &symbolCodec) :
				mSymbolCodec(symbolCodec)
			{
			}

			ExpressionCodec(SymbolCodec &&symbolCodec) :
				mSymbolCodec(std::move(symbolCodec))
			{
			}

			template <typename U, typename In>
			auto Read(In &in) const -> decltype(U(std::shared_ptr<Expressions::Expression>()));

			size_t GetWriteSize(const Expressions::Expression &obj);

			template <typename Object, typename Out>
			void Write(const Expressions::Expression &obj, Out &out);
	};
}
}
}
}

#include "Unicorn/Core/Symbolic/Expressions/Expressions.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <typename U, typename In>
	auto ExpressionCodec::Read(In &in) const ->
		decltype(U(std::shared_ptr<Expressions::Expression>()))
	{
		return U(Expressions::Expression::deserialize(detail::ExpressionReadStream<In>(&mSymbolCodec, in)));
	}

	inline size_t ExpressionCodec::GetWriteSize(const Expressions::Expression &obj)
	{
		size_t result;

		detail::ExpressionWriteSizeStream(&mSymbolCodec, &result) << obj;
		return result;
	}

	template <typename Object, typename Out>
	void ExpressionCodec::Write(const Expressions::Expression &obj, Out &out)
	{
		detail::ExpressionWriteStream<Out>(&mSymbolCodec, out) << obj;
	}
}
}
}
}

#endif
