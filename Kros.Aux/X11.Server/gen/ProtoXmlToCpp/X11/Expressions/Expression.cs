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
	public abstract class Expression
	{
		public static bool GetIsXmlName(XName xmlName)
		{
			if (xmlName == FieldRef.XmlName)
				return true;
			else if (xmlName == Literal.XmlName)
				return true;
			else if (xmlName == Operation.XmlName)
				return true;

			return false;
		}

		public static Expression FromXml(XElement xml)
		{
			var xmlName = xml.Name;

			if (xmlName == FieldRef.XmlName)
				return new FieldRef(xml);
			else if (xmlName == Literal.XmlName)
				return new Literal(xml);
			else if (xmlName == Operation.XmlName)
				return new Operation(xml);
			else
				throw new NotSupportedException("Not a supported Expression.");
		}

		public abstract bool TryEvaluate(out int value);
	}
}
