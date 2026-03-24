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
	public class Field :
		Member
	{
		public static readonly XName XmlName = XName.Get("field");
		protected static readonly XName sNameXmlName = XName.Get("name");
		protected static readonly XName sTypeXmlName = XName.Get("type");
		protected static readonly XName sEnumXmlName = XName.Get("enum");
		protected static readonly XName sMaskXmlName = XName.Get("mask");
		protected static readonly XName sAltEnumXmlName = XName.Get("altenum");

		public string Name { get; private set; }
		public IType Type { get; private set; }
		public Enum Enum { get; private set; }
		public Enum Mask { get; private set; }
		public Enum AltEnum { get; private set; }

		public Field(Protocol protocol, XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sNameXmlName)
					Name = attribute.Value;
				else if (attributeName == sTypeXmlName)
					Type = protocol.TypesByName[attribute.Value];
				else if (attributeName == sEnumXmlName)
					Enum = protocol.EnumsByName[attribute.Value];
				else if (attributeName == sMaskXmlName)
					Mask = protocol.EnumsByName[attribute.Value];
				else if (attributeName == sAltEnumXmlName)
					AltEnum = protocol.EnumsByName[attribute.Value];
				else
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown Field Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("Unknown Field Element Name: " + unknownElementName.ToString());
		}
	}
}
