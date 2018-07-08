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

		public override string ToString(int indent)
		{
			var builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("case ").Append(ConditionValue).Append(":");

			foreach (var statement in mStatements)
				builder.Append('\n').Append(statement.ToString(indent + 1));

			if (Breaks && !(mStatements.LastOrDefault() is Return))
				builder.Append('\n').Append(new Break().ToString(indent + 1));

			return builder.ToString();
		}
	}
}
