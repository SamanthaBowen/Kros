using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ArrayType :
		IType
	{
		public string BaseName
		{
			get
			{
				return ElementType.BaseName;
			}
		}

		public string Prefix
		{
			get
			{
				return ElementType.Prefix;
			}
		}

		public string Suffix
		{
			get
			{
				if (Length.HasValue)
					return ElementType.Suffix + "[" + Length.Value + "]";
				else
					return ElementType.Suffix + "[]";
			}
		}

		public IType ElementType { get; set; }
		public ulong? Length { get; set; }

		public ArrayType(IType elementType, int length)
		{
			ElementType = elementType;
			Length = (ulong)length;
		}

		public ArrayType(IType elementType, ulong length)
		{
			ElementType = elementType;
			Length = length;
		}

		public ArrayType(IType elementType)
		{
			ElementType = elementType;
			Length = null;
		}
	}
}
