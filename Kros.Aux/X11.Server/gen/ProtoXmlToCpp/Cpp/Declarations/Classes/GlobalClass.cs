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
	public class GlobalClass :
		ClassDeclaration
		<
			Namespace,
			DeclaredMemberClass,
			DeclaredMemberEnum,
			IDeclaredMemberVariable,
			IDeclaredMemberFunction,
			IDeclaredMemberFunctionTemplate,
			IDeclaredMemberFunctionGroup,
			IDeclaredMemberFunctionOverload,
			DeclaredMemberFunctionGroup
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

		IMemberFunctionGroup IClass.GetFunctionGroup(Identifier identifier)
		{
			return GetFunctionGroup(identifier);
		}

		internal override DeclaredMemberClass ConstructClass(Identifier identifier, ClassType classType, Accessibility accessibility)
		{
			return new DeclaredMemberClass(this, identifier, classType, accessibility);
		}

		internal override DeclaredMemberEnum ConstructEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility)
		{
			return new DeclaredMemberEnum(this, identifier, isEnumClass, underlyingType, accessibility);
		}

		internal override IDeclaredMemberVariable ConstructVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility)
		{
			return new DeclaredMemberVariable(this, identifier, type, isStatic, accessibility);
		}

		internal override IDeclaredMemberFunction ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility)
		{
			return new DeclaredMemberFunction(this, identifier, returnType, isStatic, accessibility);
		}

		internal override IDeclaredMemberFunctionTemplate ConstructFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		)
		{
			return new DeclaredMemberFunctionTemplate(this, identifier, templateParameters, isStatic, accessibility);
		}

		internal override DeclaredMemberFunctionGroup ConstructFunctionGroup(Identifier identifier)
		{
			return new DeclaredMemberFunctionGroup(this, identifier);
		}
	}
}
