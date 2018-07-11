using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class TypeUtilities
	{
		public static ArrayType MakeArrayType(this IType elementType)
		{
			return new ArrayType(elementType);
		}

		public static ArrayType MakeArrayType(this IType elementType, int length)
		{
			return new ArrayType(elementType, length);
		}

		public static ArrayType MakeArrayType(this IType elementType, ulong length)
		{
			return new ArrayType(elementType, length);
		}

		public static PointerType MakePointerType(this IType elementType)
		{
			return new PointerType(elementType);
		}
	}
}
