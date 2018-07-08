using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class EnumValue :
		IReferable
	{
		public Identifier Name { get; set; }
		public int Value { get; set; }

		public EnumValue(Identifier name, int value)
		{
			Name = name;
			Value = value;
		}

		public Reference Refer()
		{
			return new Reference(this);
		}
	}
}
