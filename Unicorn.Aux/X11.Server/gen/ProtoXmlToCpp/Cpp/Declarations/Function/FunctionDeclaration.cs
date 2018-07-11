using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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

		INameableScope IScoped<INameableScope>.Parent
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

		/* TODO:
		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(ReturnType).Append(" ").Append(Name).Append("(");

			bool first = true;
			foreach (var parameter in mParameters)
			{
				if (first)
					first = false;
				else
					builder.Append(", ");

				builder.Append(parameter);
			}

			builder.Append(");");

			return builder.ToString();
		}
		*/

		public string GetName(IScope scope)
		{
			// TODO: Use scope.

			if (Parent != null)
				return Parent.GetName(scope) + "::" + Identifier;
			else
				return Identifier;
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
