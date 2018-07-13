using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IClassDefinition
	{
		IEnumerable<ClassBase> Bases { get; }
		IEnumerable<IMemberDeclaration> Members { get; }

		ClassBase AddBase(IClass type, Accessibility accessibility = Accessibility.Public);

		IMemberClassDeclaration CreateClass(Identifier identifier, ClassType classType, Accessibility accessibility);
		IMemberEnumDeclaration CreateEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility);
		IMemberVariableDeclaration CreateVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility);
		IMemberFunctionDeclaration CreateFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility);
	}

	public interface IClassDefinition
	<
		out TMemberClassDeclaration,
		out	TMemberEnumDeclaration,
		out TMemberVariableDeclaration,
		out TMemberFunctionDeclaration
	> :
		IClassDefinition
		where TMemberClassDeclaration : IMemberClassDeclaration
	{
		new TMemberClassDeclaration CreateClass(Identifier identifier, ClassType classType, Accessibility accessibility);
		new TMemberEnumDeclaration CreateEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility);
		new TMemberVariableDeclaration CreateVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility);
		new TMemberFunctionDeclaration CreateFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility);
	}
}
