/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
