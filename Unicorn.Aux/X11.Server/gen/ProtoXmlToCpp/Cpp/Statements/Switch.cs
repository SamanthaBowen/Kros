using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Switch :
		LocalScopeStatement
	{
		private List<SwitchSection> mSections = new List<SwitchSection>();

		public Expression Condition { get; set; }

		internal Switch(ILocalScope parent, uint id, Expression condition) :
			base(parent, id)
		{
			Condition = condition;
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("switch (").Append(Condition.GetName(scope)).Append(")").Append('\n');

			builder.Append('\t', indent);
			builder.Append("{").Append('\n');

			foreach (var section in mSections)
				builder.Append(section.ToString(scope, indent + 1)).Append('\n');

			builder.Append('\t', indent);
			builder.Append("}");

			return builder.ToString();
		}

		public SwitchCase AddCase(Expression conditionValue)
		{
			var section = new SwitchCase(this, conditionValue);

			mSections.Add(section);
			return section;
		}

		public SwitchDefault AddDefault()
		{
			var section = new SwitchDefault(this);

			mSections.Add(section);
			return section;
		}
	}
}
