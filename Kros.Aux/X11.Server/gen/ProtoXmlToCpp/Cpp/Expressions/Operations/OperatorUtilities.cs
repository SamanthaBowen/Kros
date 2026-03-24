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
	public enum OperatorCategory :
		byte
	{
		Scope,
		SuffixUniaryish,
		PrefixUnaryish,
		MemberPointerAccess,
		Multiplicative,
		Additive,
		Shifting,
		ThreeWayComparison,
		RelationComparison,
		EqualityComparison,
		BitwiseAnding,
		BitwiseXoring,
		BitwiseOring,
		LogicalAnding,
		LogicalOring,
		CTA,	// Conditionals, Throwing, and Assignment
		Comma,
		None,
	}

	public enum OperatorAssociativity :
		byte
	{
		LeftToRight,	// A@B@C -> (A@B)@C
		RightToLeft,	// A@B@C -> A@(B@C)
	}

	public enum BinaryOperator :
		byte
	{
		Subscript,              // A[B]
		DotMemberPointer,       // A.*B
		ArrowMemberPointer,     // A->*B
		Multiply,               // A * B
		Divide,                 // A / B
		Modulo,                 // A % B
		Add,                    // A + B
		Subtract,               // A - B
		LeftShift,              // A << B
		RightShift,             // A >> B
		ThreeWayCompare,        // A <=> B
		LessThan,               // A <  B
		LessThanOrEquals,       // A <= B
		GreaterThan,            // A >  B
		GreaterThanOrEquals,    // A >= B
		Equals,                 // A == B
		NotEquals,              // A != B
		BitwiseAnd,             // A &  B
		BitwiseXor,             // A ^  B
		BitwiseOr,              // A |  B
		LogicalAnd,             // A && B
		LogicalOr,              // A || B
		Assign,					// A = B
	}

	public static class OperatorUtilities
	{
		public static OperatorAssociativity GetAssociativity(this OperatorCategory opCat)
		{
			switch (opCat)
			{
				case OperatorCategory.Scope:
				case OperatorCategory.SuffixUniaryish:
					return OperatorAssociativity.LeftToRight;
				case OperatorCategory.PrefixUnaryish:
					return OperatorAssociativity.RightToLeft;
				case OperatorCategory.MemberPointerAccess:
				case OperatorCategory.Multiplicative:
				case OperatorCategory.Additive:
				case OperatorCategory.Shifting:
				case OperatorCategory.ThreeWayComparison:
				case OperatorCategory.RelationComparison:
				case OperatorCategory.EqualityComparison:
				case OperatorCategory.BitwiseAnding:
				case OperatorCategory.BitwiseXoring:
				case OperatorCategory.BitwiseOring:
				case OperatorCategory.LogicalAnding:
				case OperatorCategory.LogicalOring:
					return OperatorAssociativity.LeftToRight;
				case OperatorCategory.CTA:
					return OperatorAssociativity.RightToLeft;
				case OperatorCategory.Comma:
					return OperatorAssociativity.LeftToRight;
				default:
					throw new InvalidOperationException();
			}
		}

		public static OperatorCategory GetCategory(this BinaryOperator op)
		{
			switch (op)
			{
				case BinaryOperator.Subscript:
					return OperatorCategory.SuffixUniaryish;
				case BinaryOperator.DotMemberPointer:
				case BinaryOperator.ArrowMemberPointer:
					return OperatorCategory.MemberPointerAccess;
				case BinaryOperator.Multiply:
				case BinaryOperator.Divide:
				case BinaryOperator.Modulo:
					return OperatorCategory.Multiplicative;
				case BinaryOperator.Add:
				case BinaryOperator.Subtract:
					return OperatorCategory.Additive;
				case BinaryOperator.LeftShift:
				case BinaryOperator.RightShift:
					return OperatorCategory.Shifting;
				case BinaryOperator.ThreeWayCompare:
					return OperatorCategory.ThreeWayComparison;
				case BinaryOperator.LessThan:
				case BinaryOperator.LessThanOrEquals:
				case BinaryOperator.GreaterThan:
				case BinaryOperator.GreaterThanOrEquals:
					return OperatorCategory.RelationComparison;
				case BinaryOperator.Equals:
				case BinaryOperator.NotEquals:
					return OperatorCategory.EqualityComparison;
				case BinaryOperator.BitwiseAnd:
					return OperatorCategory.BitwiseAnding;
				case BinaryOperator.BitwiseXor:
					return OperatorCategory.BitwiseXoring;
				case BinaryOperator.BitwiseOr:
					return OperatorCategory.BitwiseOring;
				case BinaryOperator.LogicalAnd:
					return OperatorCategory.LogicalAnding;
				case BinaryOperator.LogicalOr:
					return OperatorCategory.LogicalOring;
				case BinaryOperator.Assign:
					return OperatorCategory.CTA;
				default:
					throw new ArgumentException();
			}
		}

		public static string GetString(this BinaryOperator op)
		{
			switch (op)
			{
				case BinaryOperator.Subscript:
					return "[]";
				case BinaryOperator.DotMemberPointer:
					return ".*";
				case BinaryOperator.ArrowMemberPointer:
					return "->*";
				case BinaryOperator.Multiply:
					return "*";
				case BinaryOperator.Divide:
					return "/";
				case BinaryOperator.Modulo:
					return "%";
				case BinaryOperator.Add:
					return "+";
				case BinaryOperator.Subtract:
					return "-";
				case BinaryOperator.LeftShift:
					return "<<";
				case BinaryOperator.RightShift:
					return ">>";
				case BinaryOperator.ThreeWayCompare:
					return "<=>";
				case BinaryOperator.LessThan:
					return "<";
				case BinaryOperator.LessThanOrEquals:
					return "<=";
				case BinaryOperator.GreaterThan:
					return ">";
				case BinaryOperator.GreaterThanOrEquals:
					return ">=";
				case BinaryOperator.Equals:
					return "==";
				case BinaryOperator.NotEquals:
					return "!=";
				case BinaryOperator.BitwiseAnd:
					return "&";
				case BinaryOperator.BitwiseXor:
					return "^";
				case BinaryOperator.BitwiseOr:
					return "|";
				case BinaryOperator.LogicalAnd:
					return "&&";
				case BinaryOperator.LogicalOr:
					return "||";
				case BinaryOperator.Assign:
					return "=";
				default:
					throw new ArgumentException();
			}
		}
	}
}
