using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class PointerType :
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
				return ElementType.Prefix + "*";
			}
		}

		// TODO: Simple Prefix and Suffix will probably be wrong.
		public string Suffix
		{
			get
			{
				return ElementType.Suffix;
			}
		}

		public IType ElementType { get; set; }

		public PointerType(IType elementType)
		{
			ElementType = elementType;
		}
	}
}
