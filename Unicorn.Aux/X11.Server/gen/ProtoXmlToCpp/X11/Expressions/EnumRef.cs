using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class EnumRef :
		Expression
	{
		public static readonly XName XmlName = XName.Get("enumref");
		protected static readonly XName sEnumNameXmlName = XName.Get("ref");

		public Enum Enum { get; private set; }
		public EnumValue Value { get; private set; }

		public EnumRef(Protocol protocol, XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sEnumNameXmlName)
					Enum = protocol.EnumsByName[attribute.Value];
				else
					unknownAttributeNames.Add(attributeName);
			}

			Value = Enum.ValuesByName[xml.Value];

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown FieldRef Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown FieldRef Element Name: " + unknownElementName.ToString());
		}

		public override bool TryEvaluate(out int value)
		{
			value = Value.Value;
			return true;
		}
	}
}
