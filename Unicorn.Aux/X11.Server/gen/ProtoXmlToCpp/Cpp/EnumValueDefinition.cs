using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class EnumValueDefinition
	{
		public Identifier Name { get; set; }
		public int Value { get; set; }

		public EnumValueDefinition(Identifier name, int value)
		{
			Name = name;
			Value = value;
		}
	}
}
