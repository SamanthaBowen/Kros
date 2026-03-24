/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public enum EnumValueType
	{
		Value,
		Bit
	}

	public class EnumValue
	{
		public static readonly XName XmlName = XName.Get("item");
		protected static readonly XName sNameXmlName = XName.Get("name");
		protected static readonly XName sValueXmlName = XName.Get("value");
		protected static readonly XName sBitXmlName = XName.Get("bit");

		public string Name { get; private set; }
		public EnumValueType Type { get; private set; }
		public int Value { get; private set; }

		public EnumValue(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sNameXmlName)
					Name = attribute.Value;
				else
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (elementName == sValueXmlName)
				{
					Type = EnumValueType.Value;
					Value = int.Parse(element.Value);
				}
				else if (elementName == sBitXmlName)
				{
					Type = EnumValueType.Bit;
					Value = int.Parse(element.Value);
				}
				else
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Enum Value Attribute Name: " + unknownAttributeName.ToString());			

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Enum Value Element Name: " + unknownElementName.ToString());
		}
	}
}
