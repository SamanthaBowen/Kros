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
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Literal :
		Expression
	{
		public static implicit operator Literal(int value)
		{
			return new Literal(value);
		}

		public static implicit operator Literal(string value)
		{
			return new Literal(value);
		}

		public object Value { get; private set; }

		public Literal(int value)
		{
			Value = value;
		}

		public Literal(string value)
		{
			Value = value;
		}

		public override string GetName(IScope scope, Precedence precedence)
		{
			var builder = new StringBuilder();

			if (Value is int)
				builder.Append((int)Value);
			else if (Value is string)
			{
				// HACK: This may be buggy if these characters can be encoded as UTF-16 surrogate

				builder.Append("\"");

				foreach (char c in (string)Value)
				{
					switch (c)
					{
						case '\'':
						case '\"':
						case '?':
						case '\\':
							builder.Append('\\').Append(c);
							break;
						case '\a':
							builder.Append("\\a");
							break;
						case '\b':
							builder.Append("\\b");
							break;
						case '\f':
							builder.Append("\\f");
							break;
						case '\n':
							builder.Append("\\n");
							break;
						case '\r':
							builder.Append("\\r");
							break;
						case '\t':
							builder.Append("\\t");
							break;
						case '\v':
							builder.Append("\\v");
							break;
						default:
							if (Char.IsControl(c))
								throw new NotImplementedException();
							else
								builder.Append(c);
							break;
					}
				}

				builder.Append("\"");
			}
			else
				throw new NotSupportedException();

			return builder.ToString();
		}
	}
}
