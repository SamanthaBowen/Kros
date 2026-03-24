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
	public abstract class ErrorType :
		Type
	{
		public class ErrorCodeComparer :
			IComparer<ErrorType>
		{
			public int Compare(ErrorType x, ErrorType y)
			{
				return x.ErrorCode.CompareTo(y.ErrorCode);
			}
		}

		public static new bool GetIsXmlName(XName xmlName)
		{
			if (xmlName == ErrorRealType.XmlName)
				return true;
			else if (xmlName == ErrorTypeAlias.XmlName)
				return true;

			return false;
		}

		public static new ErrorType FromXml(Protocol protocol, XElement xml)
		{
			var xmlName = xml.Name;

			if (xmlName == ErrorRealType.XmlName)
				return new ErrorRealType(protocol, xml);
			else if (xmlName == ErrorTypeAlias.XmlName)
				return new ErrorTypeAlias(xml);
			else
				throw new NotSupportedException("Not a supported Type.");
		}

		protected static new bool SupportsAttribute(XName attributeName)
		{
			if (attributeName == sErrorCodeXmlName)
				return true;
			else if (Type.SupportsAttribute(attributeName))
				return true;

			return false;
		}

		protected static new bool SupportsElement(XName elementName)
		{
			if (Type.SupportsElement(elementName))
				return true;

			return false;
		}

		private static readonly XName sErrorCodeXmlName = XName.Get("number");

		public byte ErrorCode { get; private set; }

		public ErrorType(XElement xml) :
			base(xml)
		{
			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sErrorCodeXmlName)
					ErrorCode = byte.Parse(attribute.Value);
			}
		}
	}
}
