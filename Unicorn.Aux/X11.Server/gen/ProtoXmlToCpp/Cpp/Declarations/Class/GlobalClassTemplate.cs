using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalClassTemplate :
		ClassDeclaration
		<
			Namespace,
			IMemberClassDeclaration,
			IMemberEnumDeclaration,
			IMemberVariableDeclaration,
			IMemberFunctionDeclaration
		>,
		IGlobalDeclaration, IClassTemplate
	{
		public GlobalClassTemplate(Identifier identifier, ClassType classType = ClassType.Class) :
			this(null, identifier, classType)
		{
		}

		internal GlobalClassTemplate(Namespace parent, Identifier identifier, ClassType classType = ClassType.Class) :
			base(parent, identifier, classType)
		{
		}

		public IClass MakeInstance(IEnumerable<ITemplateArgument> arguments)
		{
			return new TemplateInstanceClass(this, arguments);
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
	}
}
