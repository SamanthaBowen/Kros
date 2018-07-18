using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class SwitchCase :
		SwitchSection
	{
		public Expression ConditionValue { get; set; }

		internal SwitchCase(Switch parent, Expression conditionValue) :
			base(parent)
		{
			ConditionValue = conditionValue;
		}

		public override string ToString(IScope scope, int indent)
		{
			var builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("case ").Append(ConditionValue.GetName(scope)).Append(":");

			if (mStatements.Statements.Any())
				builder.Append('\n').Append(mStatements.ToString(scope, indent + 1));

			if (Breaks && !(mStatements.Statements.LastOrDefault() is Return))
				builder.Append('\n').Append(new Break().ToString(scope, indent + 1));

			return builder.ToString();
		}
	}
}
