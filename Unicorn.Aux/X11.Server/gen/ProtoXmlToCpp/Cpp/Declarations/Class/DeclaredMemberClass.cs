using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class DeclaredMemberClass :
		MemberClassDeclaration, IDeclaredClass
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
	}
}
