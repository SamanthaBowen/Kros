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
	public class TypeAlias :
		Type
	{
		public static readonly XName XmlName = XName.Get("typedef");
		protected static readonly new XName sNameXmlName = XName.Get("newname");
		protected static readonly XName sAliasXmlName = XName.Get("oldname");

		public Type Alias { get; private set; }

		public TypeAlias(Protocol protocol, XElement xml) :
			base(xml.Attribute(sNameXmlName).Value, xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sAliasXmlName)
					Alias = protocol.TypesByName[attribute.Value];
				else if ((attributeName != sNameXmlName) && !Type.SupportsAttribute(attributeName))
					unknownAttributeNames.Add(attributeName);
			}

			foreach (var element in xml.Elements())
			{
				var elementName = element.Name;

				if (!Type.SupportsElement(elementName))
					unknownElementNames.Add(elementName);
			}

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("\tUnknown Type Alias Attribute Name: " + unknownAttributeName.ToString());

			foreach (var unknownElementName in unknownElementNames)
				Console.WriteLine("\tUnknown Type Alias Element Name: " + unknownElementName.ToString());
		}
	}
}
