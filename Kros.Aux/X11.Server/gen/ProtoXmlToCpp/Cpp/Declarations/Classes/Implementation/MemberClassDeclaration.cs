/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class MemberClassDeclaration
	<
		TMemberClassDeclaration,
		TMemberEnumDeclaration,
		TMemberVariableDeclaration,
		TMemberFunctionDeclaration,
		TMemberFunctionTemplateDeclaration,
		TMemberFunctionDeclarationGroup,
		TMemberFunctionOverloadDeclaration,
		TMemberFunctionDeclarationGroupImpl
	> :
		ClassDeclaration
		<
			IClassDeclaration,
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration,
			TMemberFunctionTemplateDeclaration,
			TMemberFunctionDeclarationGroup,
			TMemberFunctionOverloadDeclaration,
			TMemberFunctionDeclarationGroupImpl
		>,
		IMemberClassDeclaration
		where TMemberClassDeclaration : IMemberClassDeclaration
		where TMemberEnumDeclaration : IMemberEnumDeclaration
		where TMemberVariableDeclaration : IMemberVariableDeclaration
		where TMemberFunctionDeclaration : TMemberFunctionOverloadDeclaration
		where TMemberFunctionTemplateDeclaration : IMemberFunctionTemplateDeclaration, TMemberFunctionOverloadDeclaration
		where TMemberFunctionDeclarationGroup : IMemberFunctionDeclarationGroup
		where TMemberFunctionOverloadDeclaration : IMemberFunctionDeclaration
		where TMemberFunctionDeclarationGroupImpl : FunctionDeclarationGroup<TMemberFunctionOverloadDeclaration>, TMemberFunctionDeclarationGroup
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
			IMemberFunctionDeclaration,
			IMemberFunctionTemplateDeclaration,
			IMemberFunctionDeclarationGroup,
			IMemberFunctionDeclaration,
			MemberFunctionDeclarationGroup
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

		internal override IMemberFunctionDeclaration ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return new MemberFunctionDeclaration(this, identifier, returnType, isStatic, accessibility);
		}

		internal override IMemberFunctionTemplateDeclaration ConstructFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		)
		{
			return new MemberFunctionTemplateDeclaration(this, identifier, templateParameters, isStatic, accessibility);
		}

		internal override MemberFunctionDeclarationGroup ConstructFunctionGroup(Identifier identifier)
		{
			return new MemberFunctionDeclarationGroup(this, identifier);
		}
	}
}
