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

		public SwitchCase(Expression conditionValue)
		{
			ConditionValue = conditionValue;
		}

		public override string ToString(IScope scope, int indent)
		{
			var builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("case ").Append(ConditionValue.GetName(scope)).Append(":");

			foreach (var statement in mStatements)
				builder.Append('\n').Append(statement.ToString(scope, indent + 1));

			if (Breaks && !(mStatements.LastOrDefault() is Return))
				builder.Append('\n').Append(new Break().ToString(scope, indent + 1));

			return builder.ToString();
		}
	}
}
