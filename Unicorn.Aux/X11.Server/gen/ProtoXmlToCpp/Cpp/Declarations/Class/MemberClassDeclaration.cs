using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class MemberClassDeclaration
	<
		TMemberClassDeclaration,
		TMemberEnumDeclaration,
		TMemberVariableDeclaration,
		TMemberFunctionDeclaration
	> :
		ClassDeclaration
		<
			IClassDeclaration,
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>,
		IMemberClassDeclaration
		where TMemberClassDeclaration : IMemberClassDeclaration
		where TMemberEnumDeclaration : IMemberEnumDeclaration
		where TMemberVariableDeclaration : IMemberVariableDeclaration
		where TMemberFunctionDeclaration : IMemberFunctionDeclaration
	{
		public Accessibility Accessibility { get; set; }

		internal MemberClassDeclaration(IClassDeclaration parent, Identifier identifier, ClassType classType, Accessibility accessibility) :
			base(parent, identifier, classType)
		{
			Accessibility = accessibility;
		}
	}

	public class MemberClassDeclaration :
		MemberClassDeclaration
		<
			MemberClassDeclaration,
			MemberEnumDeclaration,
			MemberVariableDeclaration,
			MemberFunctionDeclaration
		>
	{
		internal MemberClassDeclaration(IClassDeclaration parent, Identifier identifier, ClassType classType, Accessibility accessibility) :
			base(parent, identifier, classType, accessibility)
		{
		}

		internal override MemberClassDeclaration ConstructClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			return new MemberClassDeclaration(this, identifier, classType, accessibility);
		}

		internal override MemberEnumDeclaration ConstructEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility)
		{
			return new MemberEnumDeclaration(this, identifier, isEnumClass, underlyingType, accessibility);
		}

		internal override MemberVariableDeclaration ConstructVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			return new MemberVariableDeclaration(this, identifier, type, isStatic, accessibility);
		}

		internal override MemberFunctionDeclaration ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return new MemberFunctionDeclaration(this, identifier, returnType, isStatic, accessibility);
		}
	}
}
