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
using System.Linq;
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class ClassDeclaration
	<
		TParent,
		TMemberClassDeclaration,
		TMemberEnumDeclaration,
		TMemberVariableDeclaration,
		TMemberFunctionDeclaration,
		TMemberFunctionTemplateDeclaration,
		TMemberFunctionDeclarationGroup,
		TMemberFunctionOverloadDeclaration,
		TMemberFunctionDeclarationGroupImpl
	> :
		IClassDeclaration
		where TParent : class, INameableScope
		where TMemberClassDeclaration : IMemberClassDeclaration
		where TMemberEnumDeclaration : IMemberEnumDeclaration
		where TMemberVariableDeclaration : IMemberVariableDeclaration
		where TMemberFunctionDeclaration : TMemberFunctionOverloadDeclaration
		where TMemberFunctionTemplateDeclaration : IMemberFunctionTemplateDeclaration, TMemberFunctionOverloadDeclaration
		where TMemberFunctionDeclarationGroup : IMemberFunctionDeclarationGroup
		where TMemberFunctionOverloadDeclaration : IMemberFunctionDeclaration
		where TMemberFunctionDeclarationGroupImpl : FunctionDeclarationGroup<TMemberFunctionOverloadDeclaration>, TMemberFunctionDeclarationGroup
	{
		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }

		public IClassDefinition
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration,
			TMemberFunctionTemplateDeclaration,
			TMemberFunctionDeclarationGroup
		>
		Definition { get; private set; } = null;

		public ClassType ClassType { get; set; }

		IScope IScoped<IScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		IClassDefinition IClassDeclaration.Definition
		{
			get
			{
				return Definition;
			}
		}

		internal ClassDeclaration(TParent parent, Identifier identifier, ClassType classType)
		{
			Parent = parent;
			Identifier = identifier;
			ClassType = classType;
		}

		public sealed override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			if ((Parent == null) || (scope?.IsUsing(Parent) ?? false))
				return Identifier;
			else
				return Parent.GetName(scope) + "::" + Identifier;
		}

		public bool IsUsing(INameable nameable)
		{
			if (this == nameable)
				return true;
			else
				return Parent?.IsUsing(nameable) ?? false;
		}

		public
		IClassDefinition
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration,
			TMemberFunctionTemplateDeclaration,
			TMemberFunctionDeclarationGroup
		>
		Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition =
				new ClassDefinition
				<
					TParent,
					TMemberClassDeclaration,
					TMemberEnumDeclaration,
					TMemberVariableDeclaration,
					TMemberFunctionDeclaration,
					TMemberFunctionTemplateDeclaration,
					TMemberFunctionDeclarationGroup,
					TMemberFunctionOverloadDeclaration,
					TMemberFunctionDeclarationGroupImpl
				>
				(this);

			return Definition;
		}

		IClassDefinition IClassDeclaration.Define()
		{
			return Define();
		}

		public TMemberVariableDeclaration GetVariable(Identifier identifier)
		{
			return Definition.GetVariable(identifier);
		}

		IMemberVariableDeclaration IClassDeclaration.GetVariable(Identifier identifier)
		{
			return GetVariable(identifier);
		}

		public TMemberFunctionDeclarationGroup GetFunctionGroup(Identifier identifier)
		{
			return Definition.GetFunctionGroup(identifier);
		}

		IMemberFunctionDeclarationGroup IClassDeclaration.GetFunctionGroup(Identifier identifier)
		{
			return GetFunctionGroup(identifier);
		}

		internal abstract TMemberClassDeclaration ConstructClass(Identifier identifier, ClassType classType, Accessibility accessibility);
		internal abstract TMemberEnumDeclaration ConstructEnum(Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility);
		internal abstract TMemberVariableDeclaration ConstructVariable(Identifier identifier, IType type, bool isStatic, Accessibility accessibility);
		internal abstract TMemberFunctionDeclaration ConstructFunction(Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility);

		internal abstract TMemberFunctionTemplateDeclaration ConstructFunctionTemplate
		(
			Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters,
			bool isStatic, Accessibility accessibility
		);

		internal abstract TMemberFunctionDeclarationGroupImpl ConstructFunctionGroup(Identifier identifier);
	}
}
