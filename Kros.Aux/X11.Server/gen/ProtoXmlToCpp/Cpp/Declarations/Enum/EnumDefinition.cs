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

		public EnumValue AddValue(Identifier name, int value)
		{
			var enumValueDef = new EnumValue(mDeclaration, name, value);

			mValues.Add(enumValueDef);
			return enumValueDef;
		}

		public EnumValue AddValue(KeyValuePair<Identifier, int> enumValue)
		{
			return AddValue(enumValue.Key, enumValue.Value);
		}

		public void AddValues(IEnumerable<KeyValuePair<Identifier, int>> enumValues)
		{
			foreach (var enumValue in enumValues)
				AddValue(enumValue);
		}
	}
}
