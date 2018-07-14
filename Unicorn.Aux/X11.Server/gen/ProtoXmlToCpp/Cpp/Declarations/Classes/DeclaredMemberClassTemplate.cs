using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberClassTemplate :
		MemberClassDeclaration
		<
			IMemberClassDeclaration,
			IMemberEnumDeclaration,
			IMemberVariableDeclaration,
			IMemberFunctionDeclaration,
			IMemberFunctionTemplateDeclaration,
			IMemberFunctionDeclarationGroup,
			IMemberFunctionDeclaration,
			MemberFunctionDeclarationGroup
		>,
		IDeclaredClassTemplate
	{
		private List<TemplateParameter> mTemplateParameters = new List<TemplateParameter>();

		public IEnumerable<TemplateParameter> TemplateParameters
		{
			get
			{
				return mTemplateParameters;
			}
		}

		internal DeclaredMemberClassTemplate(IDeclaredClass parent, Identifier identifier, ClassType classType, Accessibility accessibility) :
			base(parent, identifier, classType, accessibility)
		{
		}

		public TemplateParameter AddTemplateParameter(Identifier identifier, ITemplateParameterType type)
		{
			var templateParameter = new TemplateParameter(identifier, type);

			mTemplateParameters.Add(templateParameter);
			return templateParameter;
		}

		public IClass MakeInstance(IEnumerable<ITemplateArgument> templateArguments)
		{
			return new TemplateInstanceClass(this, templateArguments);
		}

		internal override IMemberClassDeclaration ConstructClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			return new MemberClassDeclaration(this, identifier, classType, accessibility);
		}

		internal override IMemberEnumDeclaration ConstructEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility)
		{
			return new MemberEnumDeclaration(this, identifier, isEnumClass, underlyingType, accessibility);
		}

		internal override IMemberVariableDeclaration ConstructVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			return new MemberVariableDeclaration(this, identifier, type, isStatic, accessibility);
		}

		internal override IMemberFunctionDeclaration ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return new MemberFunctionDeclaration(this, identifier, returnType, isStatic, accessibility);
		}

		internal override IMemberFunctionTemplateDeclaration ConstructFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		)
		{
			return new MemberFunctionTemplateDeclaration(this, identifier, templateParameters, isStatic, accessibility);
		}

		internal override MemberFunctionDeclarationGroup ConstructFunctionGroup(Identifier identifier)
		{
			return new MemberFunctionDeclarationGroup(this, identifier);
		}
	}
}
