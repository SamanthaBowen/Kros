using System;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class BinaryOperation :
		Expression
	{
		public Expression LeftExpression { get; private set; }
		public Expression RightExpression { get; private set; }
		public BinaryOperator Operator { get; private set; }

		public BinaryOperation(Expression left, BinaryOperator op, Expression right)
		{
			LeftExpression = left;
			RightExpression = right;
			Operator = op;
		}

		public override string GetName(IScope scope, Precedence precedence)
		{
			var operatorCategory = Operator.GetCategory();

			StringBuilder builder = new StringBuilder();
			bool explicitOrder = precedence.GetIsExplicit(operatorCategory);

			if (explicitOrder)
				builder.Append("(");

			var leftP = new Precedence(operatorCategory, OperandPosition.Left);
			var rightP = new Precedence(operatorCategory, OperandPosition.Right);

			switch (Operator)
			{
				case BinaryOperator.Subscript:
					builder.Append(LeftExpression.GetName(scope, leftP)).Append("[").Append(RightExpression.GetName(scope, rightP)).Append("]");
					break;
				case BinaryOperator.DotMemberPointer:
				case BinaryOperator.ArrowMemberPointer:
					builder.Append(LeftExpression.GetName(scope, leftP)).Append(Operator.GetString()).Append(RightExpression.GetName(scope, rightP));
					break;
				case BinaryOperator.Multiply:
				case BinaryOperator.Divide:
				case BinaryOperator.Modulo:
				case BinaryOperator.Add:
				case BinaryOperator.Subtract:
				case BinaryOperator.LeftShift:
				case BinaryOperator.RightShift:
				case BinaryOperator.ThreeWayCompare:
				case BinaryOperator.LessThan:
				case BinaryOperator.LessThanOrEquals:
				case BinaryOperator.GreaterThan:
				case BinaryOperator.GreaterThanOrEquals:
				case BinaryOperator.Equals:
				case BinaryOperator.NotEquals:
				case BinaryOperator.BitwiseAnd:
				case BinaryOperator.BitwiseXor:
				case BinaryOperator.BitwiseOr:
				case BinaryOperator.LogicalAnd:
				case BinaryOperator.LogicalOr:
				case BinaryOperator.Assign:
					builder.Append(LeftExpression.GetName(scope, leftP)).Append(" ").Append(Operator.GetString()).Append(" ").Append(RightExpression.GetName(scope, rightP));
					break;
			}

			if (explicitOrder)
				builder.Append(")");

			return builder.ToString();
		}
	}
}
