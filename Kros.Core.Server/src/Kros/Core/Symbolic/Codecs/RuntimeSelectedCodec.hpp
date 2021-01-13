#ifndef Unicorn_Core_Symbolic_Codecs_RuntimeSelectedCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RuntimeSelectedCodec_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class RuntimeSelectedCodec
	{
		private:
			// TODO: localtype(type) mType;
		public:
			constexpr RuntimeSelectedCodec()
			{
				/*
					if _type is primitive (unit, bool, int(_Bits), uint(_Bits))
						PrimitiveCodec
					else if _type is array
						ArrayCodec
					else if _type is tuple
						TupleCodec
					else if _type is list or other standard immutable collection
						ListCodec
					else if _type = unicode
						Utf8Codec
					else if _type.instancewith : _o->_type
						RuntimeSelectedCodec(_o)
					else if _type = nullable({})
						NullCodec
					else if _type is optional(_e)
						OptionalCodec(RuntimeSelectedCodec(_e))
					else if _type = expression
						ExpressionCodec
					else if _type = symbol
						SymbolCodec
					else if _type = type
						TypeCodec
					else if _type is transient remote object
						RemoteObjectCodec
					else
						ObjectCodec
				*/
			}

			template <typename U, typename In>
			U Read(In &in) const
			{

			}

			template <typename U>
			constexpr size_t GetWriteSize(const U &obj) const
			{

			}

			template <typename U, typename Out>
			void Write(const U &obj, Out &out) const
			{

			}
	};
}
}
}
}

#endif
