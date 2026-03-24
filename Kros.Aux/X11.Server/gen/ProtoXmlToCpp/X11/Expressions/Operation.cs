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
using System.Linq;
using System.Xml.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.X11
{
	public enum Operator
	{
		BitwiseAnd,
		Multiply,
		Divide,
	}

	public class Operation :
		Expression
	{
		public static readonly XName XmlName = XName.Get("op");
		protected static readonly XName sOperatorXmlName = XName.Get("op");

		public Operator Operator { get; private set; }
		public Expression Operand0 { get; private set; }
		public Expression Operand1 { get; private set; }

		public Operation(XElement xml)
		{
			HashSet<XName> unknownAttributeNames = new HashSet<XName>();
			HashSet<XName> unknownElementNames = new HashSet<XName>();

			foreach (var attribute in xml.Attributes())
			{
				var attributeName = attribute.Name;

				if (attributeName == sOperatorXmlName)
				{
					switch (attribute.Value)
					{
						case "&":
							Operator = Operator.BitwiseAnd;
							break;
						case "*":
							Operator = Operator.Multiply;
							break;
						case "/":
							Operator = Operator.Divide;
							break;
						default:
							throw new NotSupportedException("Operator not supported.");
					}
				}
				else
					unknownAttributeNames.Add(attributeName);
			}

			var elements = xml.Elements().ToArray();

			if (elements.Length != 2)
				throw new NotSupportedException("Only 2 operands are supported.");

			Operand0 = Expression.FromXml(elements[0]);
			Operand1 = Expression.FromXml(elements[1]);

			foreach (var unknownAttributeName in unknownAttributeNames)
				Console.WriteLine("Unknown FieldRef Attribute Name: " + unknownAttributeName.ToString());
		}

		public override bool TryEvaluate(out int value)
		{
			int lhs;
			int rhs;

			if (Operand0.TryEvaluate(out lhs) && Operand1.TryEvaluate(out rhs))
			{
				switch (Operator)
				{
					case Operator.BitwiseAnd:
						value = lhs & rhs;
						break;
					case Operator.Multiply:
						value = lhs * rhs;
						break;
					case Operator.Divide:
						value = lhs / rhs;
						break;
					default:
						throw new ArgumentException();
				}

				return true;
			}
			else
			{
				value = 0;
				return false;
			}
		}
	}
}
