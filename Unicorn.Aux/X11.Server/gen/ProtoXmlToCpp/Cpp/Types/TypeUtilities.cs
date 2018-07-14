using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class TypeUtilities
	{
		public static Construct Construct(this IType type, params Expression[] arguments)
		{
			return new Construct(type, arguments);
		}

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

		public static ConstType MakeConstType(this IType elementType)
		{
			return new ConstType(elementType);
		}

		public static ReferenceType MakeConstRefType(this IType elementType)
		{
			return elementType.MakeConstType().MakeReferenceType();
		}

		public static PointerType MakePointerType(this IType elementType)
		{
			return new PointerType(elementType);
		}

		public static ReferenceType MakeReferenceType(this IType elementType)
		{
			return new ReferenceType(elementType);
		}
	}
}
