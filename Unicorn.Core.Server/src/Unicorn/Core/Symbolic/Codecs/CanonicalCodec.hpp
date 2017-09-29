#ifndef Unicorn_Core_Symbolic_Codecs_CanonicalCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_CanonicalCodec_hpp

#include "ExpressionCodec.hpp"
#include "ObjectCodec.hpp"
#include "Unicorn/Core/Symbolic/SymbolicCanonical.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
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
			U Read(In &in) const
			{
				auto class_ = SymbolicType(ExpressionCodec(mContext).Read<std::shared_ptr<Expressions::Expression>>(in));
				auto argument = ObjectCodec(mContext).Read<SymbolicObject>(in);

				return SymbolicCanonical(class_, argument);
			}

			size_t GetWriteSize(const SymbolicCanonical &obj) const
			{
				return
					ExpressionCodec(mContext).GetWriteSize(obj.Class.GetUniqueExpression()) +
					ObjectCodec(mContext).GetWriteSize(*obj.Argument);
			}

			template <typename Out>
			void Write(const SymbolicCanonical &obj, Out &out) const
			{
				ExpressionCodec(mContext).Write(obj.Class.GetUniqueExpression(), out);
				ObjectCodec(mContext).Write(*obj.Argument, out);
			}
	};
}
}
}
}

#endif
