using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Primitive :
		IType
	{
		public string BaseName
		{
			get
			{
				return Identifier;
			}
		}

		public string Prefix
		{
			get
			{
				return "";
			}
		}

		public string Suffix
		{
			get
			{
				return "";
			}
		}

		public Identifier Identifier { get; private set; }

		public Primitive(Identifier identifier)
		{
			Identifier = identifier;
		}
	}
}
