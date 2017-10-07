#ifndef Unicorn_Core_Symbolic_Codecs_CanonicalCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_CanonicalCodec_hpp

#include "Unicorn/Core/Symbolic/SymbolicCanonical.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
	namespace Codecs
	{
		template <boost::endian::order EncodedOrder = boost::endian::order::native, typename ArgumentCodec = ObjectCodec<EncodedOrder>>
		class CanonicalCodec
		{
			private:
				const std::shared_ptr<Context> mContext;
			public:
				CanonicalCodec(const std::shared_ptr<Context> context) :
					mContext(context)
				{
				}

				template <typename U, typename In>
				U Read(In &in) const;

				size_t GetWriteSize(const SymbolicCanonical &obj) const;

				template <typename Out>
				void Write(const SymbolicCanonical &obj, Out &out) const;
		};
	}
	}
}
}

#include "ExpressionCodec.hpp"
#include "ObjectCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <boost::endian::order EncodedOrder, typename ArgumentCodec>
	template <typename U, typename In>
	U CanonicalCodec<EncodedOrder, ArgumentCodec>::Read(In &in) const
	{
		auto class_ = SymbolicType(ExpressionCodec<EncodedOrder>(mContext).template Read<std::shared_ptr<Expressions::Expression>>(in));
		auto argument = ArgumentCodec(mContext).template Read<SymbolicObject>(in);

		return SymbolicCanonical(class_, argument);
	}

	template <boost::endian::order EncodedOrder, typename ArgumentCodec>
	inline size_t CanonicalCodec<EncodedOrder, ArgumentCodec>::GetWriteSize(const SymbolicCanonical &obj) const
	{
		return
			ExpressionCodec<EncodedOrder>(mContext).GetWriteSize(obj.Class.GetUniqueExpression()) +
			ArgumentCodec(mContext).GetWriteSize(*obj.Argument);
	}

	template <boost::endian::order EncodedOrder, typename ArgumentCodec>
	template <typename Out>
	inline void CanonicalCodec<EncodedOrder, ArgumentCodec>::Write(const SymbolicCanonical &obj, Out &out) const
	{
		ExpressionCodec<EncodedOrder>(mContext).Write(obj.Class.GetUniqueExpression(), out);
		ArgumentCodec(mContext).Write(*obj.Argument, out);
	}
}
}
}
}

#endif
