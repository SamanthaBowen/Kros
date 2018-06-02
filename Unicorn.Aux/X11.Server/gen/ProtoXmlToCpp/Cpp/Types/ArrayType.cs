using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ArrayType :
		Type
	{
		public sealed override string BaseName
		{
			get
			{
				return ElementType.ToString();
			}
		}

		public sealed override string Prefix
		{
			get
			{
				return "";
			}
		}

		public sealed override string Suffix
		{
			get
			{
				if (Length.HasValue)
					return "[" + Length.Value.ToString() + "]";
				else
					return "[]";
			}
		}

		public Type ElementType { get; set; }
		public ulong? Length { get; set; }

		public ArrayType(Type elementType, int length)
		{
			ElementType = elementType;
			Length = (ulong)length;
		}

		public ArrayType(Type elementType, ulong length)
		{
			ElementType = elementType;
			Length = length;
		}

		public ArrayType(Type elementType)
		{
			ElementType = elementType;
			Length = null;
		}
	}
}
