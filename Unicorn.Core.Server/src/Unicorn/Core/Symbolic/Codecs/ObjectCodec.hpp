#ifndef Unicorn_Core_Symbolic_Codecs_ObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ObjectCodec_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class ObjectCodec
	{
		public:
			constexpr ObjectCodec()
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				/*
					category = PrimitiveCodec<uint8>.Read<Category>();

					if category is primitive (unit, bool, int(_Bits), uint(_Bits))
						PrimitiveCodec
					else if category is array
						ArrayCodec(ObjectCodec)
					else if _type is tuple
						TupleCodec(ObjectCodec)
					else if _type is list or other standard immutable collection
						ListCodec(ObjectCodec)
					else if _type = unicode
						Utf8Codec
					else if InstanceWith
						type = ?.Read<type>();
						_type.instancewith : _o->_type
						RuntimeSelectedCodec(_o)
					else if _type = nullable({})
						NullCodec
					else if _type is optional(_e)
						OptionalCodec(ObjectCodec)
					else if _type = expression
						ExpressionCodec
					else if _type = symbol
						SymbolCodec
					else if _type = type
						TypeCodec
					else if _type is transient remote object
						RemoteObjectCodec
					else
						throw exception
				*/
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
