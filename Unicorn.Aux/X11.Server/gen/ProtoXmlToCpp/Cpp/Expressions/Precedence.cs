using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public enum OperandPosition :
		byte
	{
		Unary,
		Left,
		Right,
	}

	public struct Precedence
	{
		public OperatorCategory OperatorCategory { get; private set; }
		public OperandPosition OperandPosition { get; private set; }

		public Precedence(OperatorCategory category, OperandPosition position)
		{
			OperatorCategory = category;
			OperandPosition = position;
		}

		public bool GetIsImplicit(OperatorCategory inner)
		{
			if (inner < OperatorCategory)
				return true;
			else if (inner > OperatorCategory)
				return false;
			else
			{
				if (OperandPosition == OperandPosition.Unary)
					return true;

				switch (OperatorCategory.GetAssociativity())
				{
					case OperatorAssociativity.LeftToRight:
						return OperandPosition == OperandPosition.Left;
					case OperatorAssociativity.RightToLeft:
						return OperandPosition == OperandPosition.Right;
					default:
						return false;
				}
			}
		}

		public bool GetIsExplicit(OperatorCategory inner)
		{
			return !GetIsImplicit(inner);
		}
	}
}
