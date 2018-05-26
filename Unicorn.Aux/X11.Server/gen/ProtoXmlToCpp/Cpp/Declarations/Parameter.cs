using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Parameter
	{
		public Identifier Name { get; set; }
		public Type Type { get; set; }

		public Parameter(Identifier name, Type type)
		{
			Name = name;
			Type = type;
		}

		public sealed override string ToString()
		{
			return Type.ToString() + " " + Name.ToString();
		}

		public Reference Refer()
		{
			return new Reference(Name);
		}
	}
}
