using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Protocols
{
	public class EnumRef :
		Expression
	{
		public static readonly XName XmlName = XName.Get("enumref");
		protected static readonly XName sEnumNameXmlName = XName.Get("ref");

		private string mEnumName;
		private string mValueName;

		public EnumRef(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sEnumNameXmlName)
					mEnumName = attribute.Value;
				else
					unknownAttributeNames.Add(attributeName);
			}

			mValueName = xml.Value;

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
	}
}
