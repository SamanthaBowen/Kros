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
	public class NamespaceDefinition
	{
		private Namespace mDeclaration;
		private List<IGlobalDeclaration> mChildren = new List<IGlobalDeclaration>();
		private Dictionary<Identifier, GlobalFunctionGroup> mFunctionGroups = new Dictionary<Identifier, GlobalFunctionGroup>();

		public IEnumerable<IGlobalDeclaration> Children
		{
			get
			{
				return mChildren;
			}
		}

		internal NamespaceDefinition(Namespace declaration)
		{
			mDeclaration = declaration;
		}

		public GlobalFunctionGroup GetFunctionGroup(Identifier identifier)
		{
			return mFunctionGroups[identifier];
		}

		public Namespace CreateNamespace(Identifier identifier)
		{
			var child = new Namespace(mDeclaration, identifier);

			mChildren.Add(child);
			return child;
		}

		public GlobalClass CreateClass(Identifier identifier, ClassType classType = ClassType.Class)
		{
			var child = new GlobalClass(mDeclaration, identifier, classType);

			mChildren.Add(child);
			return child;
		}

		public GlobalClass CreateStruct(Identifier identifier)
		{
			return CreateClass(identifier, ClassType.Struct);
		}

		public GlobalClassTemplate CreateClassTemplate(Identifier identifier, ClassType classType = ClassType.Class)
		{
			var child = new GlobalClassTemplate(mDeclaration, identifier, classType);

			mChildren.Add(child);
			return child;
		}

		public GlobalClassTemplate CreateClassTemplate(Identifier identifier, ClassType classType, params KeyValuePair<Identifier, ITemplateParameterType>[] parameters)
		{
			var child = CreateClassTemplate(identifier, classType);

			foreach (var param in parameters)
				child.AddTemplateParameter(param.Key, param.Value);

			return child;
		}

		public GlobalClassTemplate CreateClassTemplate(Identifier identifier, params KeyValuePair<Identifier, ITemplateParameterType>[] parameters)
		{
			return CreateClassTemplate(identifier, ClassType.Class, parameters);
		}

		public GlobalClassTemplate CreateStructTemplate(Identifier identifier)
		{
			return CreateClassTemplate(identifier, ClassType.Struct);
		}

		public GlobalClassTemplate CreateStructTemplate(Identifier identifier, params KeyValuePair<Identifier, ITemplateParameterType>[] parameters)
		{
			return CreateClassTemplate(identifier, ClassType.Struct, parameters);
		}

		public GlobalEnum CreateEnum(Identifier identifier, bool isEnumClass, IType underlyingType = null)
		{
			var child = new GlobalEnum(mDeclaration, identifier, isEnumClass, underlyingType);

			mChildren.Add(child);
			return child;
		}

		public GlobalEnum CreateEnumClass(Identifier identifier, IType underlyingType = null)
		{
			return CreateEnum(identifier, true, underlyingType);
		}

		public GlobalVariable CreateVariable(Identifier identifier, IType type)
		{
			var child = new GlobalVariable(mDeclaration, identifier, type);

			mChildren.Add(child);
			return child;
		}

		public GlobalFunction CreateFunction(Identifier identifier, IType returnType)
		{
			var child = GetOrCreateFunctionGroup(identifier).CreateOverload(returnType);

			mChildren.Add(child);
			return child;
		}

		public GlobalFunction CreateFunction(Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters)
		{
			var function = CreateFunction(identifier, returnType);
			function.AddParameters(parameters);

			return function;
		}

		public GlobalFunctionTemplate CreateFunctionTemplate(Identifier identifier, IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters)
		{
			var child = GetOrCreateFunctionGroup(identifier).CreateTemplateOverload(templateParameters);

			mChildren.Add(child);
			return child;
		}

		public GlobalFunctionTemplate CreateFunctionTemplate(Identifier identifier, params KeyValuePair<Identifier, ITemplateParameterType>[] templateParameters)
		{
			return CreateFunctionTemplate(identifier, (IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>>)templateParameters);
		}

		internal GlobalFunctionGroup GetOrCreateFunctionGroup(Identifier identifier)
		{
			GlobalFunctionGroup group;

			if (!mFunctionGroups.TryGetValue(identifier, out group))
			{
				group = new GlobalFunctionGroup(mDeclaration, identifier);
				mFunctionGroups.Add(identifier, group);
			}

			return group;
		}
	}
}
