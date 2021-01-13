using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Primitive :
		IType
	{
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

		public string GetName(IScope scope = null)
		{
			return Identifier;
		}

		public string GetBaseName(IScope scope = null)
		{
			return GetName();
		}
	}
}
