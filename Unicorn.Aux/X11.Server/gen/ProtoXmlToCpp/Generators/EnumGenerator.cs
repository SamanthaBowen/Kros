using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public class EnumGenerator
	{
		public EnumGenerator()
		{
		}

		public Cpp.EnumClassDefinition Generate(X11.Protocol protocol, Cpp.Environment environment, X11.Enum enum_)
		{
			var enumValues = enum_.Values.Select((x) => x.Value);
			var enumDef = new Cpp.EnumClassDefinition(enum_.Name, environment.GetEnumAutoUnderlyingType(enumValues.Min(), enumValues.Max()));

			foreach (var value in enum_.Values)
				enumDef.AddValue(value.Name, value.Value);

			return enumDef;
		}
	}
}
