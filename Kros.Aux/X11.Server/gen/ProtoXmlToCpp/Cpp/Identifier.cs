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

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public struct Identifier
	{
		// TODO: Use offical set of invalid characters.
		private static readonly char[] InvalidCharacters =
			new char[]
			{
				'`', '~', '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '-', '=', '+',
				'\t', '[', '{', ']', '}', '\\', '|',
				';', ':', '\'', '\"', '\n', '\r',
				',', '<', '.', '>', '/', '?',
				' '
			};

		public static IEnumerable<string> ReservedKeywords
		{
			get
			{
				yield return "class";
				yield return "struct";
			}
		}

		public static implicit operator string(Identifier identifier)
		{
			return identifier.Value;
		}

		public static implicit operator Identifier(string str)
		{
			return new Identifier(str);
		}

		public static Identifier MakeValidIdentifier(string value)
		{
			value = value.Split(InvalidCharacters).Aggregate((x, y) => x + y);

			if (ReservedKeywords.Contains(value))
				value += "_";

			return value;
		}

		private static string AssertValid(string value)
		{
			// TODO: Use proper system.

			if (value.IndexOfAny(InvalidCharacters) >= 0)
				throw new ArgumentException("Invalid C++ Identifier (probably)");

			if (ReservedKeywords.Contains(value))
				throw new ArgumentException("Reserved C++ keywords cannot be a C++ identifier.");

			return value;
		}

		public string Value
		{
			get
			{
				return mValue;
			}
			set
			{
				mValue = AssertValid(value);
			}
		}

		private string mValue;

		public Identifier(string value) :
			this()
		{
			Value = value;
		}

		public override string ToString()
		{
			return Value;
		}
	}
}
