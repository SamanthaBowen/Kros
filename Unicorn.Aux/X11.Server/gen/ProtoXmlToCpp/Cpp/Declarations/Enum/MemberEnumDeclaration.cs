using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberEnumDeclaration :
		EnumDeclaration<IClassDeclaration>, IMemberDeclaration
	{
		public Accessibility Accessibility { get; set; }

		internal MemberEnumDeclaration(IClassDeclaration parent, Identifier identifier, bool isEnumClass, Accessibility accessibility) :
			base(parent, identifier, isEnumClass)
		{
			Accessibility = accessibility;
		}
	}
}
