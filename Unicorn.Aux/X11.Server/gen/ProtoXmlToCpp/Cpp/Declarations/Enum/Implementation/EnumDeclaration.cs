using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class EnumDeclaration<TParent> :
		IEnumDeclaration
		where TParent : class, INameableScope
	{
		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public EnumDefinition Definition { get; private set; } = null;
		public bool IsEnumClass { get; set; }
		public IType UnderlyingType { get; set; }

		INameableScope IScoped<INameableScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		internal EnumDeclaration(TParent parent, Identifier identifier, bool isEnumClass, IType underlyingType)
		{
			Parent = parent;
			Identifier = identifier;
			IsEnumClass = isEnumClass;
			UnderlyingType = underlyingType;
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

		public EnumDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new EnumDefinition(this);
			return Definition;
		}

		public EnumDefinition Define(IEnumerable<KeyValuePair<Identifier, int>> values)
		{
			var def = Define();
			def.AddValues(values);
			return def;
		}
	}
}
