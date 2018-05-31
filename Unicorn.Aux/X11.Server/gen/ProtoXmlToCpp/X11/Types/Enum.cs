using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class Enum :
		Type
	{
		public static readonly XName XmlName = XName.Get("enum");

		private List<EnumValue> mValues = new List<EnumValue>();

		public IEnumerable<EnumValue> Values
		{
			get
			{
				return mValues;
			}
		}

		public IReadOnlyDictionary<string, EnumValue> ValuesByName
		{
			get
			{
				return mValues.ToDictionary((x) => x.Name);
			}
		}

		public Enum(XElement xml) :
			base(xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (!Type.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (elementName == EnumValue.XmlName)
					mValues.Add(new EnumValue(element));
				else if (!Type.SupportsElement(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Enum Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Enum Element Name: " + unknownElementName.ToString());
		}
	}
}
