using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberEnumDeclaration :
		EnumDeclaration<IClassDeclaration>, IMemberEnumDeclaration
	{
		public Accessibility Accessibility { get; set; }

		internal MemberEnumDeclaration(IClassDeclaration parent, Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility) :
			base(parent, identifier, isEnumClass, underlyingType)
		{
			Accessibility = accessibility;
		}
	}
}
