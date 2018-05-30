using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class EnumClassDefinition :
		Declaration
	{
		private Identifier mUnderlyingType;
		private List<EnumValueDefinition> mValues;

		public EnumClassDefinition(QualifiedIdentifier name, Identifier underlyingType) :
			base(name)
		{
			mUnderlyingType = underlyingType;
			mValues = new List<EnumValueDefinition>();
		}

		public sealed override string ToString(int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append("enum class ").Append(Name).Append(" :").Append('\n');

			builder.Append('\t', indent).Append('\t');
			builder.Append(mUnderlyingType).Append('\n');

			builder.Append('\t', indent);
			builder.Append("{").Append('\n');

			foreach (var enumValueDef in mValues)
			{
				builder.Append('\t', indent).Append('\t');
				builder.Append(enumValueDef.Name).Append(" = ").Append(enumValueDef.Value).Append(",").Append('\n');
			}

			builder.Append('\t', indent);
			builder.Append("};");

			return builder.ToString();
		}

		public EnumValueDefinition AddValue(Identifier name, int value)
		{
			var enumValueDef = new EnumValueDefinition(name, value);

			mValues.Add(enumValueDef);
			return enumValueDef;
		}
	}
}
