using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public enum ClassType
	{
		Class,
		Struct
	}

	public static class ClassTypeUtilities
	{
		public static string GetKeyword(this ClassType classType)
		{
			switch (classType)
			{
				case ClassType.Class:
					return "class";
				case ClassType.Struct:
					return "struct";
				default:
					return "class";
			}
		}
	}

	public class ClassDefinition :
		MemberDeclaration
	{
		public ClassType ClassType { get; set; }

		private List<BaseDeclaration> mBases = new List<BaseDeclaration>();
		private List<MemberDeclaration> mMembers = new List<MemberDeclaration>();
		private Accessibility mCurrentAccessibility;

		public ClassDefinition(QualifiedIdentifier identifier, ClassType classType = ClassType.Class, Accessibility accessibility = Accessibility.Default) :
			base(identifier, true, accessibility)
		{
			ClassType = classType;
			mCurrentAccessibility = Accessibility.Default;
		}

		public override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			if (mBases.Count > 0)
			{
				builder.Append('\t', indent);
				builder.Append(ClassType.GetKeyword()).Append(" ").Append(Name).Append('\n');

				builder.Append('\t', indent).Append('\t');

				bool first = true;
				foreach (var base_ in mBases)
				{
					if (first)
						first = false;
					else
						builder.Append(", ");

					builder.Append(base_.ToString());
				}

				builder.Append('\n');
			}
			else
			{
				builder.Append('\t', indent);
				builder.Append("class ").Append(Name).Append('\n');
			}

			builder.Append('\t', indent);
			builder.Append("{").Append('\n');

			Accessibility accessibility = Accessibility.Default;

			foreach (var member in mMembers)
			{
				if (member.Accessibility != accessibility)
				{
					accessibility = member.Accessibility;

					builder.Append('\t', indent).Append('\t');
					builder.Append(accessibility.GetKeyword()).Append(":").Append('\n');
				}

				if (accessibility == Accessibility.Default)
					builder.Append(member.ToString(indent + 1)).Append('\n');
				else
					builder.Append(member.ToString(indent + 2)).Append('\n');
			}

			builder.Append('\t', indent);
			builder.Append("};");

			return builder.ToString();
		}

		public BaseDeclaration DeclareBase(Type type)
		{
			return DeclareBase(type, Accessibility.Public);
		}

		public BaseDeclaration DeclareBase(Type type, Accessibility accessibility)
		{
			var declaration = new BaseDeclaration(type, accessibility);

			mBases.Add(declaration);
			return declaration;
		}

		public MemberVariableDeclaration DeclareVariable(Identifier identifier, Type type)
		{
			if (ClassType == ClassType.Struct)
			{
				if (mCurrentAccessibility == Accessibility.Default)
					return DeclareVariable(identifier, type, false, mCurrentAccessibility);
			}

			return DeclareVariable(identifier, type, false, Accessibility.Private);
		}

		public MemberVariableDeclaration DeclareVariable(Identifier identifier, Type type, Accessibility accessibility)
		{
			return DeclareVariable(identifier, type, false, accessibility);
		}

		public MemberVariableDeclaration DeclareVariable(Identifier identifier, Type type, bool isStatic, Accessibility accessibility)
		{
			var declaration = new MemberVariableDeclaration(identifier, type, isStatic, accessibility);

			mMembers.Add(declaration);
			mCurrentAccessibility = declaration.Accessibility;

			return declaration;
		}

		public ClassDefinition DefineClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			var declaration = new ClassDefinition(identifier, classType, accessibility);

			mMembers.Add(declaration);
			mCurrentAccessibility = declaration.Accessibility;

			return declaration;
		}

		public T AddDeclaration<T>(T declaration)
			where T : MemberDeclaration
		{
			mMembers.Add(declaration);
			return declaration;
		}
	}
}
