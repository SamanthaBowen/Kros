using System;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
