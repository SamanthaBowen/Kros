#ifndef Unicorn_Core_Symbolic_Codecs_ExpressionCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ExpressionCodec_hpp

#include "RemoteReferenceCodec.hpp"
#include "SymbolCodec.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
	namespace Codecs
	{
		template <boost::endian::order EncodedOrder>
		class RemoteObjectCodec;

		template <boost::endian::order EncodedOrder, typename RemoteObjectCodecT>
		class ObjectCodec;

		namespace detail
		{
			template <boost::endian::order EncodedOrder, typename In>
			class ExpressionReadStream
			{
				private:
					In &mIn;
					const SymbolCodec<EncodedOrder> *mSymbolCodec;
					const ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> *mObjectCodec;
				public:
					ExpressionReadStream(const SymbolCodec<EncodedOrder> *symbolCodec, const ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> *objectCodec, In &in) :
						mIn(in),
						mSymbolCodec(symbolCodec),
						mObjectCodec(objectCodec)
					{
					}

					inline ExpressionReadStream &operator>>(char &out)
					{
						out = PrimitiveCodec<char>().Read<char>(mIn);
						return *this;
					}

					inline ExpressionReadStream &operator>>(Expressions::Expression::ExpressionType &out)
					{
						out = PrimitiveCodec<char>().Read<Expressions::Expression::ExpressionType>(mIn);
						return *this;
					}

					inline ExpressionReadStream &operator>>(Symbol &out)
					{
						out = mSymbolCodec->template Read<Symbol>(mIn);
						return *this;
					}

					inline ExpressionReadStream &operator>>(RemoteReference &out)
					{
						out = RemoteReferenceCodec<EncodedOrder>().template Read<RemoteReference>(mIn);
						return *this;
					}

					ExpressionReadStream &operator>>(SymbolicObject &out);
			};

			template <boost::endian::order EncodedOrder>
			class ExpressionWriteSizeStream
			{
				private:
					size_t *mSize;
					const SymbolCodec<EncodedOrder> *mSymbolCodec;
					const ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> *mObjectCodec;
				public:
					ExpressionWriteSizeStream(const SymbolCodec<EncodedOrder> *symbolCodec, const ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> *objectCodec, size_t *size) :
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

					inline ExpressionWriteSizeStream &operator<<(const Symbol &obj)
					{
						(*mSize) += mSymbolCodec->GetWriteSize(obj);
						return *this;
					}

					inline constexpr ExpressionWriteSizeStream &operator<<(RemoteReference obj)
					{
						(*mSize) += RemoteReferenceCodec<EncodedOrder>().GetWriteSize(obj);
						return *this;
					}

					inline ExpressionWriteSizeStream &operator<<(const SymbolicObject &obj);
			};

			template <boost::endian::order EncodedOrder, typename Out>
			class ExpressionWriteStream
			{
				private:
					Out &mOut;
					const SymbolCodec<EncodedOrder> *mSymbolCodec;
					const ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> *mObjectCodec;
				public:
					ExpressionWriteStream(const SymbolCodec<EncodedOrder> *symbolCodec, const ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> *objectCodec, Out &out) :
						mOut(out),
						mSymbolCodec(symbolCodec),
						mObjectCodec(objectCodec)
					{
					}

					inline ExpressionWriteStream &operator<<(char obj)
					{
						PrimitiveCodec<char>().Write(obj, mOut);
						return *this;
					}

					inline ExpressionWriteStream &operator<<(Expressions::Expression::ExpressionType obj)
					{
						PrimitiveCodec<char>().Write(obj, mOut);
						return *this;
					}

					inline ExpressionWriteStream &operator<<(const Symbol &obj)
					{
						mSymbolCodec->Write(obj, mOut);
						return *this;
					}

					inline ExpressionWriteStream &operator<<(RemoteReference obj)
					{
						RemoteReferenceCodec<EncodedOrder>().Write(obj, mOut);
						return *this;
					}

					inline ExpressionWriteStream &operator<<(const SymbolicObject &obj);
			};
		}

		template <boost::endian::order EncodedOrder = boost::endian::order::native, typename ContextT = Core::Context>
		class ExpressionCodec
		{
			private:
				SymbolCodec<EncodedOrder> mSymbolCodec;
				ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> mObjectCodec;
			public:
				explicit ExpressionCodec(const std::shared_ptr<ContextT> &context) :
					mSymbolCodec(context),
					mObjectCodec(context)
				{
				}

				explicit ExpressionCodec(const SymbolCodec<EncodedOrder> &symbolCodec, const ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> &objectCodec) :
					mSymbolCodec(symbolCodec),
					mObjectCodec(objectCodec)
				{
				}

				explicit ExpressionCodec(SymbolCodec<EncodedOrder> &&symbolCodec, ObjectCodec<EncodedOrder, RemoteObjectCodec<EncodedOrder>> &&objectCodec) :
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

#include "ObjectCodec.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expressions.hpp"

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
		template <boost::endian::order EncodedOrder, typename In>
		inline ExpressionReadStream<EncodedOrder, In> &ExpressionReadStream<EncodedOrder, In>::operator>>(SymbolicObject &out)
		{
			out = mObjectCodec->template Read<SymbolicObject>(mIn);
			return *this;
		}

		template <boost::endian::order EncodedOrder>
		inline ExpressionWriteSizeStream<EncodedOrder> &ExpressionWriteSizeStream<EncodedOrder>::operator<<(const SymbolicObject &obj)
		{
			(*mSize) += mObjectCodec->GetWriteSize(obj);
			return *this;
		}

		template <boost::endian::order EncodedOrder, typename Out>
		inline ExpressionWriteStream<EncodedOrder, Out> &ExpressionWriteStream<EncodedOrder, Out>::operator<<(const SymbolicObject &obj)
		{
			mObjectCodec->Write(obj, mOut);
			return *this;
		}
	}

	template <boost::endian::order EncodedOrder, typename ContextT>
	template <typename U, typename In>
	auto ExpressionCodec<EncodedOrder, ContextT>::Read(In &in) const ->
		decltype(U(std::shared_ptr<Expressions::Expression>()))
	{
		return U(Expressions::Expression::deserialize(detail::ExpressionReadStream<EncodedOrder, In>(&mSymbolCodec, &mObjectCodec, in)));
	}

	template <boost::endian::order EncodedOrder, typename ContextT>
	inline size_t ExpressionCodec<EncodedOrder, ContextT>::GetWriteSize(const Expressions::Expression &obj)
	{
		size_t result;

		detail::ExpressionWriteSizeStream<EncodedOrder>(&mSymbolCodec, &mObjectCodec, &result) << obj;
		return result;
	}

	template <boost::endian::order EncodedOrder, typename ContextT>
	inline size_t ExpressionCodec<EncodedOrder, ContextT>::GetWriteSize(const std::shared_ptr<const Expressions::Expression> &obj)
	{
		size_t result;

		detail::ExpressionWriteSizeStream<EncodedOrder>(&mSymbolCodec, &mObjectCodec, &result) << *obj;
		return result;
	}

	template <boost::endian::order EncodedOrder, typename ContextT>
	template <typename Out>
	void ExpressionCodec<EncodedOrder, ContextT>::Write(const Expressions::Expression &obj, Out &out)
	{
		detail::ExpressionWriteStream<EncodedOrder, Out>(&mSymbolCodec, &mObjectCodec, out) << obj;
	}

	template <boost::endian::order EncodedOrder, typename ContextT>
	template <typename Out>
	void ExpressionCodec<EncodedOrder, ContextT>::Write(const std::shared_ptr<const Expressions::Expression> &obj, Out &out)
	{
		detail::ExpressionWriteStream<EncodedOrder, Out>(&mSymbolCodec, &mObjectCodec, out) << *obj;
	}
}
}
}
}

#endif
