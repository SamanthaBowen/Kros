using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalClass :
		ClassDeclaration
		<
			Namespace,
			DeclaredMemberClass,
			DeclaredMemberEnum,
			DeclaredMemberVariable,
			DeclaredMemberFunction
		>,
		IGlobalDeclaration, IDeclaredClass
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

		public GlobalClass(Identifier identifier, ClassType classType = ClassType.Class) :
			this(null, identifier, classType)
		{
		}

		internal GlobalClass(Namespace parent, Identifier identifier, ClassType classType = ClassType.Class) :
			base(parent, identifier, classType)
		{
		}

		public string GetBaseName(IScope scope = null)
		{
			return GetName(scope);
		}

		internal override DeclaredMemberClass ConstructClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			return new DeclaredMemberClass(this, identifier, classType, accessibility);
		}

		internal override DeclaredMemberEnum ConstructEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility)
		{
			return new DeclaredMemberEnum(this, identifier, isEnumClass, underlyingType, accessibility);
		}

		internal override DeclaredMemberVariable ConstructVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			return new DeclaredMemberVariable(this, identifier, type, isStatic, accessibility);
		}

		internal override DeclaredMemberFunction ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return new DeclaredMemberFunction(this, identifier, returnType, isStatic, accessibility);
		}
	}
}
