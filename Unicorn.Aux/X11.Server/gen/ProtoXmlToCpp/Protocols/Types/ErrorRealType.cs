using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public class ErrorRealType :
		ErrorType
	{
		public static readonly XName XmlName = XName.Get("error");

		private Structure mStructure;

		public ErrorRealType(XElement xml) :
			base(xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			mStructure = new Structure(xml);

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (!ErrorType.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (!ErrorType.SupportsElement(elementName) && !Member.GetIsXmlName(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Error Type Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Error Type Element Name: " + unknownElementName.ToString());
		}
	}
}
