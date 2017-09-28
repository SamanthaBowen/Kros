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
				const ObjectCodec *mObjectCodec;
			public:
				ExpressionReadStream(const SymbolCodec *symbolCodec, const ObjectCodec *objectCodec, In &in) :
					mIn(in),
					mSymbolCodec(symbolCodec),
					mObjectCodec(objectCodec)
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

				inline ExpressionReadStream &operator>>(SymbolicObject &out)
				{
					out = mObjectCodec->Read<SymbolicObject>(mIn);
					return *this;
				}
		};

		class ExpressionWriteSizeStream
		{
			private:
				size_t *mSize;
				const SymbolCodec *mSymbolCodec;
				const ObjectCodec *mObjectCodec;
			public:
				ExpressionWriteSizeStream(const SymbolCodec *symbolCodec, const ObjectCodec *objectCodec, size_t *size) :
					mSize(size),
					mSymbolCodec(symbolCodec),
					mObjectCodec(objectCodec)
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

				inline ExpressionWriteSizeStream &operator<<(const SymbolicObject &obj)
				{
					(*mSize) += mObjectCodec->GetWriteSize(obj);
					return *this;
				}
		};

		template <typename Out>
		class ExpressionWriteStream
		{
			private:
				Out &mOut;
				const SymbolCodec *mSymbolCodec;
				const ObjectCodec *mObjectCodec;
			public:
				ExpressionWriteStream(const SymbolCodec *symbolCodec, const ObjectCodec *objectCodec, Out &out) :
					mOut(out),
					mSymbolCodec(symbolCodec),
					mObjectCodec(objectCodec)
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

				inline ExpressionWriteStream &operator<<(const SymbolicObject &obj)
				{
					mObjectCodec->Write(obj, mOut);
					return *this;
				}
		};
	}

	class ExpressionCodec
	{
		private:
			SymbolCodec mSymbolCodec;
			ObjectCodec mObjectCodec;
		public:
			explicit ExpressionCodec(const std::shared_ptr<Context> &context) :
				mSymbolCodec(context),
				mObjectCodec(context)
			{
			}

			explicit ExpressionCodec(const SymbolCodec &symbolCodec, const ObjectCodec &objectCodec) :
				mSymbolCodec(symbolCodec),
				mObjectCodec(objectCodec)
			{
			}

			explicit ExpressionCodec(SymbolCodec &&symbolCodec, ObjectCodec &&objectCodec) :
				mSymbolCodec(std::move(symbolCodec)),
				mObjectCodec(std::move(objectCodec))
			{
			}

			template <typename U, typename In>
			auto Read(In &in) const -> decltype(U(std::shared_ptr<Expressions::Expression>()));

			size_t GetWriteSize(const Expressions::Expression &obj);
			size_t GetWriteSize(const std::shared_ptr<const Expressions::Expression> &obj);

			template <typename Out>
			void Write(const Expressions::Expression &obj, Out &out);

			template <typename Out>
			void Write(const std::shared_ptr<const Expressions::Expression> &obj, Out &out);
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
		return U(Expressions::Expression::deserialize(detail::ExpressionReadStream<In>(&mSymbolCodec, &mObjectCodec, in)));
	}

	inline size_t ExpressionCodec::GetWriteSize(const Expressions::Expression &obj)
	{
		size_t result;

		detail::ExpressionWriteSizeStream(&mSymbolCodec, &mObjectCodec, &result) << obj;
		return result;
	}

	inline size_t ExpressionCodec::GetWriteSize(const std::shared_ptr<const Expressions::Expression> &obj)
	{
		size_t result;

		detail::ExpressionWriteSizeStream(&mSymbolCodec, &mObjectCodec, &result) << *obj;
		return result;
	}

	template <typename Out>
	void ExpressionCodec::Write(const Expressions::Expression &obj, Out &out)
	{
		detail::ExpressionWriteStream<Out>(&mSymbolCodec, &mObjectCodec, out) << obj;
	}

	template <typename Out>
	void ExpressionCodec::Write(const std::shared_ptr<const Expressions::Expression> &obj, Out &out)
	{
		detail::ExpressionWriteStream<Out>(&mSymbolCodec, &mObjectCodec, out) << *obj;
	}
}
}
}
}

#endif
