using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ClassDefinition
	{
		private Class mDeclaration;

		private List<ClassBase> mBases = new List<ClassBase>();
		private List<IMember> mMembers = new List<IMember>();
		private Accessibility mCurrentAccessibility = Accessibility.Default;

		public IEnumerable<ClassBase> Bases
		{
			get
			{
				return mBases;
			}
		}

		public IEnumerable<IMember> Members
		{
			get
			{
				return mMembers;
			}
		}

		internal ClassDefinition(Class declaration)
		{
			mDeclaration = declaration;
		}

		public ClassBase AddBase(IType type)
		{
			return AddBase(type, Accessibility.Public);
		}

		public ClassBase AddBase(IType type, Accessibility accessibility)
		{
			var declaration = new ClassBase(type, accessibility);

			mBases.Add(declaration);
			return declaration;
		}

		public Variable CreateVariable(Identifier identifier, IType type)
		{
			if (mDeclaration.ClassType == ClassType.Struct)
			{
				if (mCurrentAccessibility == Accessibility.Default)
					return CreateVariable(identifier, type, false, mCurrentAccessibility);
			}

			return CreateVariable(identifier, type, false, Accessibility.Private);
		}

		public Variable CreateVariable(Identifier identifier, IType type, Accessibility accessibility)
		{
			return CreateVariable(identifier, type, false, accessibility);
		}

		public Variable CreateVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			var member = new Variable(mDeclaration, identifier, type, isStatic, accessibility);

			mMembers.Add(member);
			mCurrentAccessibility = member.Accessibility;

			return member;
		}

		public Class CreateClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			var member = new Class(mDeclaration, identifier, classType, accessibility);

			mMembers.Add(member);
			mCurrentAccessibility = member.Accessibility;

			return member;
		}

		public Class CreateClass(Identifier identifier, Accessibility accessibility)
		{
			return CreateClass(identifier, ClassType.Class, accessibility);
		}
	}
}
