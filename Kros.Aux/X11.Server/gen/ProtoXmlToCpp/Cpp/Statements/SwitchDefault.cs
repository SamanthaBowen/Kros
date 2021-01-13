using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class SwitchDefault :
		SwitchSection
	{
		internal SwitchDefault(Switch parent) :
			base(parent)
		{
		}

		public override string ToString(IScope scope, int indent)
		{
			var builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("default:");

			if (mStatements.Statements.Any())
				builder.Append('\n').Append(mStatements.ToString(scope, indent + 1));

			if (Breaks)
				builder.Append('\n').Append(new Break().ToString(scope, indent + 1));

			return builder.ToString();
		}
	}
}
