using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ArrayType :
		Type
	{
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

		public sealed override string ToString()
		{
			StringBuilder builder = new StringBuilder();

			builder.Append(ElementType).Append("[");

			if (Length.HasValue)
				builder.Append(Length.Value);

			builder.Append("]");

			return builder.ToString();
		}
	}
}
