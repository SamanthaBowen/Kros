using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberEnum :
		MemberEnumDeclaration, IDeclaredEnum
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

		internal DeclaredMemberEnum(IClassDeclaration parent, Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility) :
			base(parent, identifier, isEnumClass, underlyingType, accessibility)
		{
		}

		public string GetBaseName(IScope scope)
		{
			return GetName(scope);
		}
	}
}
