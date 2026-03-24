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
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public abstract class Member
	{
		public static bool GetIsXmlName(XName xmlName)
		{
			if (xmlName == ExpressedField.XmlName)
				return true;
			else if (xmlName == Field.XmlName)
				return true;
			else if (xmlName == List.XmlName)
				return true;
			else if (xmlName == Pad.XmlName)
				return true;
			else if (xmlName == Switch.XmlName)
				return true;

			return false;
		}

		public static Member FromXml(Protocol protocol, XElement xml)
		{
			var xmlName = xml.Name;

			if (xmlName == ExpressedField.XmlName)
				return new ExpressedField(protocol, xml);
			else if (xmlName == Field.XmlName)
				return new Field(protocol, xml);
			else if (xmlName == List.XmlName)
				return new List(protocol, xml);
			else if (xmlName == Pad.XmlName)
				return new Pad(xml);
			else if (xmlName == Switch.XmlName)
				return new Switch(protocol, xml);
			else
				throw new NotSupportedException("Not a supported Member.");
		}
	}
}
