using System;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Break :
		Statement
	{
		public Break()
		{
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("break;");

			return builder.ToString();
		}
	}
}
