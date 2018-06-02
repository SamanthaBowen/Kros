using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class PointerType :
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
				return "*";
			}
		}

		public sealed override string Suffix
		{
			get
			{
				return "";
			}
		}

		public Type ElementType { get; set; }

		public PointerType(Type elementType)
		{
			ElementType = elementType;
		}
	}
}
