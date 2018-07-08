using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Parameter :
		IReferable
	{
		public Identifier Name { get; set; }
		public IType Type { get; set; }

		internal Parameter(Identifier name, IType type)
		{
			Name = name;
			Type = type;
		}

		public Reference Refer()
		{
			return new Reference(this);
		}
	}
}
