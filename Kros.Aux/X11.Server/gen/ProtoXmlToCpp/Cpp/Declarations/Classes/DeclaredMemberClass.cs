using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberClass :
		MemberClassDeclaration
		<
			DeclaredMemberClass,
			DeclaredMemberEnum,
			IDeclaredMemberVariable,
			IDeclaredMemberFunction,
			IDeclaredMemberFunctionTemplate,
			IDeclaredMemberFunctionGroup,
			IDeclaredMemberFunctionOverload,
			DeclaredMemberFunctionGroup
		>,
		IDeclaredClass
	{
		public string Prefix
		{
			get
			{
				return "";
			}
		}

		public string Suffix
		{
			get
			{
				return "";
			}
		}

		internal DeclaredMemberClass(IDeclaredClass parent, Identifier identifier, ClassType classType, Accessibility accessibility) :
			base(parent, identifier, classType, accessibility)
		{
		}

		public string GetBaseName(IScope scope = null)
		{
			return GetName(scope);
		}

		IMemberFunctionGroup IClass.GetFunctionGroup(Identifier identifier)
		{
			return GetFunctionGroup(identifier);
		}

		internal override DeclaredMemberClass ConstructClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			return new DeclaredMemberClass(this, identifier, classType, accessibility);
		}

		internal override DeclaredMemberEnum ConstructEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility)
		{
			return new DeclaredMemberEnum(this, identifier, isEnumClass, underlyingType, accessibility);
		}

		internal override IDeclaredMemberVariable ConstructVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			return new DeclaredMemberVariable(this, identifier, type, isStatic, accessibility);
		}

		internal override IDeclaredMemberFunction ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return new DeclaredMemberFunction(this, identifier, returnType, isStatic, accessibility);
		}

		internal override IDeclaredMemberFunctionTemplate ConstructFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		)
		{
			return new DeclaredMemberFunctionTemplate(this, identifier, templateParameters, isStatic, accessibility);
		}

		internal override DeclaredMemberFunctionGroup ConstructFunctionGroup(Identifier identifier)
		{
			return new DeclaredMemberFunctionGroup(this, identifier);
		}
	}
}
