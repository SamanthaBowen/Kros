using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Function :
		SimpleMember, INamespaceScoped
	{
		// TODO: This Type
		private List<Parameter> mParameters = new List<Parameter>();

		public FunctionDefinition Definition { get; private set; }
		public IType ReturnType { get; set; }

		public Function(Identifier identifier, IType returnType) :
			this((Namespace)null, identifier, returnType)
		{
		}

		internal Function(Namespace parent, Identifier identifier, IType returnType) :
			base(parent, identifier)
		{
			ReturnType = returnType;
		}

		internal Function(Namespace parent, Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters) :
			this(parent, identifier, returnType)
		{
			foreach (var param in parameters)
				AddParameter(param.Key, param.Value);
		}

		internal Function(Class parent, Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility = Accessibility.Default) :
			base(parent, identifier, isStatic, accessibility)
		{
			ReturnType = returnType;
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
