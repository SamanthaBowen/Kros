using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class Expression :
		ITemplateArgument
	{
		public static implicit operator Expression(int value)
		{
			return new Literal(value);
		}

		public static BinaryOperation operator *(Expression left, Expression right)
		{
			return new BinaryOperation(left, BinaryOperator.Multiply, right);
		}

		public static BinaryOperation operator /(Expression left, Expression right)
		{
			return new BinaryOperation(left, BinaryOperator.Divide, right);
		}

		public static BinaryOperation operator +(Expression left, Expression right)
		{
			return new BinaryOperation(left, BinaryOperator.Add, right);
		}

		public static BinaryOperation operator +(Expression left, Literal right)
		{
			return left + (Expression)right;
		}

		public static BinaryOperation operator +(Literal left, Expression right)
		{
			return (Expression)left + right;
		}

		public static BinaryOperation operator -(Expression left, Expression right)
		{
			return new BinaryOperation(left, BinaryOperator.Subtract, right);
		}

		public override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			return GetName(scope, new Precedence(OperatorCategory.None, OperandPosition.Unary));
		}

		public abstract string GetName(IScope scope, Precedence precedence);

		public BinaryOperation MakeAssign(Expression right)
		{
			return new BinaryOperation(this, BinaryOperator.Assign, right);
		}

		public Dereference MakeDereference()
		{
			return new Dereference(this);
		}

		public BinaryOperation MakeLessThan(Expression right)
		{
			return new BinaryOperation(this, BinaryOperator.LessThan, right);
		}

		public BinaryOperation MakeLessThanOrEquals(Expression right)
		{
			return new BinaryOperation(this, BinaryOperator.LessThanOrEquals, right);
		}

		public BinaryOperation MakeLessThanOrEquals(Literal right)
		{
			return MakeLessThanOrEquals((Expression)right);
		}

		public BinaryOperation MakeGreaterThan(Expression right)
		{
			return new BinaryOperation(this, BinaryOperator.GreaterThan, right);
		}

		public MemberAccess Access(IMemberReferable member)
		{
			return new MemberAccess(this, member);
		}

		public Call Call(params Expression[] arguments)
		{
			return new Call(this, arguments);
		}
	}
}
