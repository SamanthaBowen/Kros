using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public class FieldRef :
		Expression
	{
		public static readonly XName XmlName = XName.Get("fieldref");

		private string mFieldName;

		public FieldRef(XElement xml)
		{
			mFieldName = xml.Value;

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

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown FieldRef Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown FieldRef Element Name: " + unknownElementName.ToString());
		}

		public override bool TryEvaluate(out int value)
		{
			value = 0;
			return false;
		}
	}
}
