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
		TMemberFunctionDeclaration,
		TMemberFunctionTemplateDeclaration,
		TMemberFunctionDeclarationGroup,
		TMemberFunctionOverloadDeclaration,
		TMemberFunctionDeclarationGroupImpl
	> :
		IClassDefinition
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration,
			TMemberFunctionTemplateDeclaration,
			TMemberFunctionDeclarationGroup
		>
		where TParent : class, INameableScope
		where TMemberClassDeclaration : IMemberClassDeclaration
		where TMemberEnumDeclaration : IMemberEnumDeclaration
		where TMemberVariableDeclaration : IMemberVariableDeclaration
		where TMemberFunctionDeclaration : TMemberFunctionOverloadDeclaration
		where TMemberFunctionTemplateDeclaration : IMemberFunctionTemplateDeclaration, TMemberFunctionOverloadDeclaration
		where TMemberFunctionDeclarationGroup : IMemberFunctionDeclarationGroup
		where TMemberFunctionOverloadDeclaration : IMemberFunctionDeclaration
		where TMemberFunctionDeclarationGroupImpl : FunctionDeclarationGroup<TMemberFunctionOverloadDeclaration>, TMemberFunctionDeclarationGroup
	{
		private
		ClassDeclaration
		<
			TParent,
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration,
			TMemberFunctionTemplateDeclaration,
			TMemberFunctionDeclarationGroup,
			TMemberFunctionOverloadDeclaration,
			TMemberFunctionDeclarationGroupImpl
		>
		mDeclaration;

		private List<ClassBase> mBases = new List<ClassBase>();
		private List<IMemberDeclaration> mMembers = new List<IMemberDeclaration>();
		private Dictionary<Identifier, TMemberVariableDeclaration> mVariables =
			new Dictionary<Identifier, TMemberVariableDeclaration>();
		private Dictionary<Identifier, TMemberFunctionDeclarationGroupImpl> mFunctionGroups =
			new Dictionary<Identifier, TMemberFunctionDeclarationGroupImpl>();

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
				TMemberFunctionDeclaration,
				TMemberFunctionTemplateDeclaration,
				TMemberFunctionDeclarationGroup,
				TMemberFunctionOverloadDeclaration,
				TMemberFunctionDeclarationGroupImpl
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

		public TMemberVariableDeclaration GetVariable(Identifier identifier)
		{
			return mVariables[identifier];
		}

		IMemberVariableDeclaration IClassDefinition.GetVariable(Identifier identifier)
		{
			return GetVariable(identifier);
		}

		public TMemberFunctionDeclarationGroup GetFunctionGroup(Identifier identifier)
		{
			return mFunctionGroups[identifier];
		}

		IMemberFunctionDeclarationGroup IClassDefinition.GetFunctionGroup(Identifier identifier)
		{
			return GetFunctionGroup(identifier);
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
			mVariables.Add(identifier, declaration);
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
			GetOrCreateFunctionGroup(identifier).AddOverload(declaration);

			mMembers.Add(declaration);
			return declaration;
		}

		IMemberFunctionDeclaration IClassDefinition.CreateFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return CreateFunction(identifier, returnType, isStatic, accessibility);
		}

		public TMemberFunctionTemplateDeclaration CreateFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		)
		{
			if (accessibility == Accessibility.Default)
				accessibility = mCurrentAccessibility;
			else
				mCurrentAccessibility = accessibility;

			var declaration = mDeclaration.ConstructFunctionTemplate(identifier, templateParameters, isStatic, accessibility);
			GetOrCreateFunctionGroup(identifier).AddOverload(declaration);

			mMembers.Add(declaration);
			return declaration;
		}

		IMemberFunctionTemplateDeclaration IClassDefinition.CreateFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		)
		{
			return CreateFunctionTemplate(identifier, templateParameters, isStatic, accessibility);
		}

		internal TMemberFunctionDeclarationGroupImpl GetOrCreateFunctionGroup(Identifier identifier)
		{
			TMemberFunctionDeclarationGroupImpl group;

			if (!mFunctionGroups.TryGetValue(identifier, out group))
			{
				group = mDeclaration.ConstructFunctionGroup(identifier);
				mFunctionGroups.Add(identifier, group);
			}

			return group;
		}
	}
}
