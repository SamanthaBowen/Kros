#ifndef Unicorn_Core_Symbolic_Codecs_CanonicalCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_CanonicalCodec_hpp

#include "ExpressionCodec.hpp"
#include "ObjectCodec.hpp"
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
		template <boost::endian::order EncodedOrder = boost::endian::order::native, typename ArgumentCodec = ObjectCodec<EncodedOrder>, typename ContextT = Core::Context>
		class CanonicalCodec
		{
			private:
				const std::shared_ptr<ContextT> mContext;
			public:
				CanonicalCodec(const std::shared_ptr<ContextT> context) :
					mContext(context)
				{
				}

				template <typename U, typename In>
				U Read(In &in) const
				{
					auto class_ = SymbolicType(ExpressionCodec<EncodedOrder>(mContext).template Read<std::shared_ptr<Expressions::Expression>>(in));
					auto argument = ArgumentCodec(mContext).template Read<SymbolicObject>(in);

					return SymbolicCanonical(class_, argument);
				}

				size_t GetWriteSize(const SymbolicCanonical &obj) const
				{
					return
						ExpressionCodec<EncodedOrder>(mContext).GetWriteSize(obj.Class.GetUniqueExpression()) +
						ArgumentCodec(mContext).GetWriteSize(*obj.Argument);
				}

				template <typename Out>
				void Write(const SymbolicCanonical &obj, Out &out) const
				{
					ExpressionCodec<EncodedOrder>(mContext).Write(obj.Class.GetUniqueExpression(), out);
					ArgumentCodec(mContext).Write(*obj.Argument, out);
				}
		};
	}
	}
}
}

#endif
