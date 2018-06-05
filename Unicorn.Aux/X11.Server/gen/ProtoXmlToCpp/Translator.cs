using System;
using System.Collections.Generic;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public class Translator
	{
		private Dictionary<X11.IType, Cpp.Type> mTypes = new Dictionary<X11.IType, Cpp.Type>();
		private X11.Protocol mProtocol;
		public Cpp.Environment Environment { get; private set; }

		public Translator(X11.Protocol protocol, Cpp.Environment environment)
		{
			mProtocol = protocol;
			Environment = environment;

			mTypes.Add(protocol.TypesByName["char"], Environment.Char);
			mTypes.Add(protocol.TypesByName["CHAR2B"], Environment.Char16);
			mTypes.Add(protocol.TypesByName["BOOL"], Environment.Bool);
			mTypes.Add(protocol.TypesByName["BOOL32"], Environment.Bool);
			mTypes.Add(protocol.TypesByName["BYTE"], Environment.Uint8);
			mTypes.Add(protocol.TypesByName["INT8"], Environment.Int8);
			mTypes.Add(protocol.TypesByName["INT16"], Environment.Int16);
			mTypes.Add(protocol.TypesByName["INT32"], Environment.Int32);
			mTypes.Add(protocol.TypesByName["CARD8"], Environment.Uint8);
			mTypes.Add(protocol.TypesByName["CARD16"], Environment.Uint16);
			mTypes.Add(protocol.TypesByName["CARD32"], Environment.Uint32);

			mTypes.Add(protocol.TypesByName["STR"], Environment.StdString);
		}

		private string FirstUpperRestLower(string str)
		{
			return str.Substring(0, 1).ToUpperInvariant() + str.Substring(1).ToLowerInvariant();
		}

		public Cpp.Identifier ToCppTypeId(string name)
		{
			//return FirstUpperRestLower(name);
			return name;
		}

		public Cpp.Identifier ToCppPrivateFieldId(string name)
		{
			return "m" + name.Split('_').Select((x) => FirstUpperRestLower(x)).Aggregate((x, y) => x + y);
		}

		public Cpp.Identifier ToCppPublicFieldId(string name)
		{
			return name.Split('_').Select((x) => FirstUpperRestLower(x)).Aggregate((x, y) => x + y);
		}

		public Cpp.Type ToCppType(X11.IType type)
		{
			if (mTypes.ContainsKey(type))
				return mTypes[type];
			else
			{
				if (type is X11.XidType)
					return ToCppType((X11.XidType)type);
				else if (type is X11.XidUnion)
					return ToCppType((X11.XidUnion)type);
				else
					return new Cpp.QualifiedType(ToCppTypeId(type.Name));
			}
		}

		private Cpp.Type ToCppType(X11.XidType type)
		{
			var name = FirstUpperRestLower(type.Name);
			var typeCpp = new Cpp.QualifiedType(name);

			return typeCpp.MakePointerType();
		}

		private Cpp.Type ToCppType(X11.XidUnion type)
		{
			var name = FirstUpperRestLower(type.Name);
			var typeCpp = new Cpp.QualifiedType(name);

			return typeCpp.MakePointerType();
		}

		public Cpp.Type ToCppListType(X11.IType type)
		{
			if (type == mProtocol.TypesByName["char"])
				return Environment.StdString;
			else if (type == mProtocol.TypesByName["CHAR2B"])
				return Environment.StdU16String;
			else
				return Environment.StdVector.TemplateInstance(ToCppType(type));
		}
	}
}
