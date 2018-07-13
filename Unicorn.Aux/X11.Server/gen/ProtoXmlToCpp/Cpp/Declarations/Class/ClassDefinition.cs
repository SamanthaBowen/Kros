using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ClassDefinition
	<
		TParent,
		TMemberClassDeclaration,
		TMemberEnumDeclaration,
		TMemberVariableDeclaration,
		TMemberFunctionDeclaration
	> :
		IClassDefinition
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		where TParent : class, INameableScope
		where TMemberClassDeclaration : IMemberClassDeclaration
		where TMemberEnumDeclaration : IMemberEnumDeclaration
		where TMemberVariableDeclaration : IMemberVariableDeclaration
		where TMemberFunctionDeclaration : IMemberFunctionDeclaration
	{
		private
		ClassDeclaration
		<
			TParent,
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
		TMemberFunctionDeclaration
		>
		mDeclaration;

		private List<ClassBase> mBases = new List<ClassBase>();
		private List<IMemberDeclaration> mMembers = new List<IMemberDeclaration>();
		private Accessibility mCurrentAccessibility = Accessibility.Default;

		public IEnumerable<ClassBase> Bases
		{
			get
			{
				return mBases;
			}
		}

		public IEnumerable<IMemberDeclaration> Members
		{
			get
			{
				return mMembers;
			}
		}

		internal ClassDefinition
		(
			ClassDeclaration
			<
				TParent,
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			declaration
		)
		{
			mDeclaration = declaration;
		}

		public ClassBase AddBase(IClass type)
		{
			return AddBase(type, Accessibility.Public);
		}

		public ClassBase AddBase(IClass type, Accessibility accessibility)
		{
			var declaration = new ClassBase(type, accessibility);

			mBases.Add(declaration);
			return declaration;
		}

		public TMemberClassDeclaration CreateClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			if (accessibility == Accessibility.Default)
				accessibility = mCurrentAccessibility;
			else
				mCurrentAccessibility = accessibility;

			var declaration = mDeclaration.ConstructClass(identifier, classType, accessibility);

			mMembers.Add(declaration);
			return declaration;
		}

		IMemberClassDeclaration IClassDefinition.CreateClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			return CreateClass(identifier, classType, accessibility);
		}

		public TMemberEnumDeclaration CreateEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility)
		{
			if (accessibility == Accessibility.Default)
				accessibility = mCurrentAccessibility;
			else
				mCurrentAccessibility = accessibility;

			var declaration = mDeclaration.ConstructEnum(identifier, isEnumClass, underlyingType, accessibility);

			mMembers.Add(declaration);
			return declaration;
		}

		IMemberEnumDeclaration IClassDefinition.CreateEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility)
		{
			return CreateEnum(identifier, isEnumClass, underlyingType, accessibility);
		}

		public TMemberVariableDeclaration CreateVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			if (accessibility == Accessibility.Default)
				accessibility = mCurrentAccessibility;
			else
				mCurrentAccessibility = accessibility;

			var declaration = mDeclaration.ConstructVariable(identifier, type, isStatic, accessibility);

			mMembers.Add(declaration);
			return declaration;
		}

		IMemberVariableDeclaration IClassDefinition.CreateVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			return CreateVariable(identifier, type, isStatic, accessibility);
		}

		public TMemberFunctionDeclaration CreateFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			if (accessibility == Accessibility.Default)
				accessibility = mCurrentAccessibility;
			else
				mCurrentAccessibility = accessibility;

			var declaration = mDeclaration.ConstructFunction(identifier, returnType, isStatic, accessibility);

			mMembers.Add(declaration);
			return declaration;
		}

		IMemberFunctionDeclaration IClassDefinition.CreateFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return CreateFunction(identifier, returnType, isStatic, accessibility);
		}
	}
}
