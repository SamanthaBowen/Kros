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

		IMemberVariableDeclaration GetVariable(Identifier identifier);
		IMemberFunctionDeclarationGroup GetFunctionGroup(Identifier identifier);

		IMemberClassDeclaration CreateClass(Identifier identifier, ClassType classType, Accessibility accessibility);
		IMemberEnumDeclaration CreateEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility);
		IMemberVariableDeclaration CreateVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility);
		IMemberFunctionDeclaration CreateFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility);

		IMemberFunctionTemplateDeclaration CreateFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		);
	}

	public interface IClassDefinition
	<
		out TMemberClassDeclaration,
		out	TMemberEnumDeclaration,
		out TMemberVariableDeclaration,
		out TMemberFunctionDeclaration,
		out TMemberFunctionTemplateDeclaration,
		out TMemberFunctionDeclarationGroup
	> :
		IClassDefinition
		where TMemberClassDeclaration : IMemberClassDeclaration
		where TMemberEnumDeclaration : IMemberEnumDeclaration
		where TMemberVariableDeclaration : IMemberVariableDeclaration
		where TMemberFunctionDeclaration : IMemberFunctionDeclaration
		where TMemberFunctionTemplateDeclaration : IMemberFunctionTemplateDeclaration
		where TMemberFunctionDeclarationGroup : IMemberFunctionDeclarationGroup
	{
		new TMemberVariableDeclaration GetVariable(Identifier identifier);
		new TMemberFunctionDeclarationGroup GetFunctionGroup(Identifier identifier);

		new TMemberClassDeclaration CreateClass(Identifier identifier, ClassType classType, Accessibility accessibility);
		new TMemberEnumDeclaration CreateEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility);
		new TMemberVariableDeclaration CreateVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility);
		new TMemberFunctionDeclaration CreateFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility);

		new TMemberFunctionTemplateDeclaration CreateFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		);
	}
}
