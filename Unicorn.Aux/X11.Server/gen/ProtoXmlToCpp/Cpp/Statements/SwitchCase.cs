using System;
using System.Collections.Generic;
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
			builder.Append("case ").Append(ConditionValue).Append(":").Append('\n');

			foreach (var statement in mStatements)
				builder.Append(statement.ToString(indent + 1)).Append('\n');

			if (Breaks)
				builder.Append(new Break().ToString(indent + 1));

			return builder.ToString();
		}
	}
}
