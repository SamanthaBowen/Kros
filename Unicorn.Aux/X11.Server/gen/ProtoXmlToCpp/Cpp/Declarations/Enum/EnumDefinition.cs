using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class EnumDefinition
	{
		private IEnumDeclaration mDeclaration;
		private List<EnumValue> mValues = new List<EnumValue>();

		public IEnumerable<EnumValue> Values
		{
			get
			{
				return mValues;
			}
		}

		internal EnumDefinition(IEnumDeclaration declaration)
		{
			mDeclaration = declaration;
		}

		/* TODO:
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
		*/

		public EnumValue AddValue(Identifier name, int value)
		{
			var enumValueDef = new EnumValue(name, value);

			mValues.Add(enumValueDef);
			return enumValueDef;
		}

		public EnumValue AddValue(KeyValuePair<string, int> enumValue)
		{
			return AddValue(enumValue.Key, enumValue.Value);
		}

		public void AddValues(IEnumerable<KeyValuePair<string, int>> enumValues)
		{
			foreach (var enumValue in enumValues)
				AddValue(enumValue);
		}
	}
}
