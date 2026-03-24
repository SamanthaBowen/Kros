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
	public abstract class FunctionDeclaration<TParent> :
		IFunctionDeclaration
		where TParent : INameableScope
	{
		private List<Parameter> mParameters = new List<Parameter>();

		public TParent Parent { get; private set; }
		public Identifier Identifier { get; private set; }
		public FunctionDefinition Definition { get; private set; }
		public IType ReturnType { get; set; }

		IScope IScoped<IScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		public IEnumerable<Parameter> Parameters
		{
			get
			{
				return mParameters;
			}
		}

		internal FunctionDeclaration(TParent parent, Identifier identifier, IType returnType)
		{
			Parent = parent;
			Identifier = identifier;
			ReturnType = returnType;

		}

		internal FunctionDeclaration(TParent parent, Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters) :
			this(parent, identifier, returnType)
		{
			foreach (var param in parameters)
				AddParameter(param.Key, param.Value);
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
			if ((nameable is Parameter) && Parameters.Contains((Parameter)nameable))
				return true;

			return Parent.IsUsing(nameable);
		}

		public Parameter AddParameter(Identifier name, IType type)
		{
			var parameter = new Parameter(name, type);

			mParameters.Add(parameter);
			return parameter;
		}

		public FunctionDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new FunctionDefinition(this);
			return Definition;
		}
	}
}
