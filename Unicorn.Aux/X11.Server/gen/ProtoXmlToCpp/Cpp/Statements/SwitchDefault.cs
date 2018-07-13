using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class SwitchDefault :
		SwitchSection
	{
		public SwitchDefault()
		{
		}

		public override string ToString(IScope scope, int indent)
		{
			var builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("default:").Append('\n');

			foreach (var statement in mStatements)
				builder.Append(statement.ToString(scope, indent + 1)).Append('\n');

			if (Breaks)
				builder.Append(new Break().ToString(scope, indent + 1));

			return builder.ToString();
		}
	}
}
