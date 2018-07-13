using System;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Return :
		Statement
	{
		public Expression Expression { get; set; }

		public Return(Expression expression)
		{
			Expression = expression;
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("return ").Append(Expression.GetName(scope)).Append(";");

			return builder.ToString();
		}
	}
}
