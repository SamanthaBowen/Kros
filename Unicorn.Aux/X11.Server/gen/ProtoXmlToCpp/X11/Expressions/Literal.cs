using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class Literal :
		Expression
	{
		public static readonly XName XmlName = XName.Get("value");

		private int mValue;

		public Literal(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				unknownElementNames.Add(elementName);
			}

			mValue = int.Parse(xml.Value);

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Literal Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Literal Element Name: " + unknownElementName.ToString());
		}

		public override bool TryEvaluate(out int value)
		{
			value = mValue;
			return true;
		}
	}
}
