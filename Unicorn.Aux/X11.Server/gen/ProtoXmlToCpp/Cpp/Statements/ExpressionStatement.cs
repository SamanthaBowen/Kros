using System;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ExpressionStatement :
		Statement
	{
		public static implicit operator ExpressionStatement(Expression expression)
		{
			return new ExpressionStatement(expression);
		}

		public Expression Expression { get; set; }

		public ExpressionStatement(Expression expression)
		{
			Expression = expression;
		}

		public sealed override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(Expression.GetName(scope)).Append(";");

			return builder.ToString();
		}
	}
}
