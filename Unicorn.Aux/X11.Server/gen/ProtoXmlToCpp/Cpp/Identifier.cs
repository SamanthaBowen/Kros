using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public struct Identifier
	{
		public static implicit operator string(Identifier identifier)
		{
			return identifier.Value;
		}

		public static implicit operator Identifier(string str)
		{
			return new Identifier(str);
		}

		private static string AssertValid(string value)
		{
			// TODO: Use proper system.

			if
			(
				value.IndexOfAny
				(
					new char[]
					{
						'`', '~', '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '-', '=', '+',
						'\t', '[', '{', ']', '}', '\\', '|',
						';', ':', '\'', '\"', '\n', '\r',
						',', '<', '.', '>', '/', '?',
						' '
					}
				) >= 0
			)
				throw new ArgumentException("Invalid C++ Identifier (probably)");
			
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
