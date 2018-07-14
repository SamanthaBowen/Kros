using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class ProtocolTranslation
	{
		private static string FirstUpperRestLower(string str)
		{
			return str.Substring(0, 1).ToUpperInvariant() + str.Substring(1).ToLowerInvariant();
		}

		private Dictionary<X11.IType, IDataTypeTranslation<X11.IType, Cpp.IType>> mDataTypeTranslations =
			new Dictionary<X11.IType, IDataTypeTranslation<X11.IType, IType>>();

		private Dictionary<X11.IType, Cpp.IType> mOverridenTypes = new Dictionary<X11.IType, Cpp.IType>();
		private Dictionary<X11.RequestType, Cpp.IType> mRequestTypes = new Dictionary<X11.RequestType, Cpp.IType>();
		private Dictionary<X11.IType, Cpp.IType> mMiscTypes = new Dictionary<X11.IType, Cpp.IType>();

		public X11.Protocol X11 { get; private set; }
		public Cpp.Environment CppEnvironment { get; private set; } = new Cpp.Environment();
		public Pregenerated Cpp { get; private set; }
		public Cpp.GlobalEnum CppMajorOpcode { get; private set; }
		public Cpp.GlobalFunction CppMajorOpcodeToString { get; private set; }
		public Cpp.GlobalEnum CppResponseType { get; private set; }
		public Cpp.GlobalFunction CppResponseTypeToString { get; private set; }

		public ProtocolTranslation(X11.Protocol x11)
		{
			Cpp = new Pregenerated(CppEnvironment);

			X11 = x11;

			AddX11Primitive(x11.PrimitivesByName["void"], CppEnvironment.UInt8);
			AddX11Primitive(x11.PrimitivesByName["char"], CppEnvironment.Char);
			AddX11Primitive(x11.PrimitivesByName["BOOL"], CppEnvironment.Bool);
			AddX11Primitive(x11.PrimitivesByName["BYTE"], CppEnvironment.UInt8);
			AddX11Primitive(x11.PrimitivesByName["INT8"], CppEnvironment.Int8);
			AddX11Primitive(x11.PrimitivesByName["INT16"], CppEnvironment.Int16);
			AddX11Primitive(x11.PrimitivesByName["INT32"], CppEnvironment.Int32);
			AddX11Primitive(x11.PrimitivesByName["CARD8"], CppEnvironment.UInt8);
			AddX11Primitive(x11.PrimitivesByName["CARD16"], CppEnvironment.UInt16);
			AddX11Primitive(x11.PrimitivesByName["CARD32"], CppEnvironment.UInt32);

			AddOverride(x11.TypesByName["CHAR2B"], CppEnvironment.Char16);

			AddOverride(x11.TypesByName["BOOL32"], CppEnvironment.Bool);
			AddOverride(x11.TypesByName["STR"], CppEnvironment.StdString);

			TranslateRegularTypes();

			foreach (var requestType in X11.RequestTypes)
				TranslateType(requestType);

			TranslateMajorOpcodeEnum();
			TranslateResponseTypeEnum();
		}

		private void AddX11Primitive(X11.Primitive x11, Cpp.Primitive cpp)
		{
			mDataTypeTranslations.Add(x11, new PrimitiveTranslation(this, x11, cpp));
		}

		private void AddOverride(X11.IType x11, Cpp.IType cpp)
		{
			mOverridenTypes.Add(x11, cpp);
		}

		private void TranslateRegularTypes()
		{
			foreach (var type in X11.NonprimitiveTypes)
				TranslateType(type);
		}

		private void TranslateType(X11.IType type)
		{
			if (type is X11.TypeAlias)
				TranslateType((X11.TypeAlias)type);
			else if (type is X11.Struct)
				TranslateType((X11.Struct)type);
			else if (type is X11.XidOriginalType)
				TranslateType((X11.XidOriginalType)type);
			else if (type is X11.XidUnion)
				TranslateType((X11.XidUnion)type);
			else
			{
				// TODO: Reenable?
				//throw new NotSupportedException();
			}
		}

		private void TranslateType(X11.TypeAlias x11)
		{
			mDataTypeTranslations.Add(x11, new AliasTranslation(this, x11));
		}

		private Cpp.GlobalClass TranslateType(X11.Struct x11)
		{
			var cpp = new StructTranslation(this, x11).CppType;
			mMiscTypes.Add(x11, cpp);

			return cpp;
		}

		private void TranslateType(X11.XidOriginalType x11)
		{
			mDataTypeTranslations.Add(x11, new XidTypeTranslation(this, x11));
		}

		private void TranslateType(X11.XidUnion x11)
		{
			mDataTypeTranslations.Add(x11, new XidTypeTranslation(this, x11));
		}

		private Cpp.GlobalClass TranslateType(X11.RequestType x11)
		{
			var cpp = new Translations.RequestTypeTranslation(this, x11).CppType;
			mRequestTypes.Add(x11, cpp);

			return cpp;
		}

		private Cpp.GlobalEnum TranslateMajorOpcodeEnum()
		{
			var requestTypes = X11.RequestTypes;

			Func<Parameter, Cpp.Statement> defaultStatementFunc =
				(obj) =>
					new Cpp.IfElse
					(
						CppEnvironment.UInt8.Construct(obj.Refer()).MakeLessThanOrEquals(127),
						new Return("Unknown(" + CppEnvironment.StdToString.Refer().Call(CppEnvironment.Int.Construct(obj.Refer())) + ")"),
						new Return("Extension(" + CppEnvironment.StdToString.Refer().Call(CppEnvironment.Int.Construct(obj.Refer())) + ")")
					);

			Cpp.GlobalFunction toString;
			CppMajorOpcode =
				CreateEnumClass
				(
					"MajorOpcode",
					requestTypes.Select((x) => new KeyValuePair<Identifier, int>(GetCppId(x), x.MajorOpcode)),
					defaultStatementFunc,
					out toString
				);
			CppMajorOpcodeToString = toString;
			return CppMajorOpcode;
		}

		private Cpp.GlobalEnum TranslateResponseTypeEnum()
		{
			KeyValuePair<Identifier, int>[] builtins =
				new KeyValuePair<Identifier, int>[2]
				{
					new KeyValuePair<Identifier, int>("Error", 0),
					new KeyValuePair<Identifier, int>("Reply", 1)
				};

			var events = X11.EventTypes.ToDictionary((x) => GetCppId(x), (x) => (int)x.ResponseType);

			Cpp.GlobalFunction toString;
			CppResponseType =
				CreateEnumClass
				(
					"ResponseType",
					builtins.Union(events),
					/* TODO: Default Statement */ null,
					out toString
				);
			CppResponseTypeToString = toString;
			return CppResponseType;
		}

		private Cpp.GlobalEnum CreateEnumClass
		(
			Identifier enumName, IEnumerable<KeyValuePair<Identifier, int>> values, Func<Parameter, Statement> defaultStatementFunc,
			out Cpp.GlobalFunction toString
		)
		{
			var enumCpp = Cpp.UnicornAuxX11.Namespace.Definition.CreateEnumClass(enumName, CppEnvironment.GetEnumAutoUnderlyingType(values.Min((x) => x.Value), values.Max((x) => x.Value)));
			enumCpp.Define(values.OrderBy((x) => x.Value));

			toString =
				Cpp.UnicornAuxX11.Namespace.Definition.CreateFunction("to_string", CppEnvironment.StdString);
			var toStringObjParam = toString.AddParameter("obj", enumCpp);

			var toStringDef = toString.Define();
			var switch_ = toStringDef.Body.AddSwitch(toStringObjParam.Refer());

			foreach (var value in enumCpp.Definition.Values)
			{
				var case_ = switch_.AddCase(value.Refer());
				case_.AddReturn(new Cpp.Literal(value.Identifier));
			}

			if (defaultStatementFunc != null)
			{
				var defaultStatement = defaultStatementFunc(toStringObjParam);

				switch_.AddDefault().AddStatement(defaultStatement);
			}

			return enumCpp;
		}

		public IDataTypeTranslation<X11.IType, Cpp.IType> GetTranslation(X11.IType x11Type)
		{
			if (x11Type is X11.Primitive)
				return mDataTypeTranslations[x11Type];
			else if (x11Type is X11.TypeAlias)
				return mDataTypeTranslations[x11Type];
			else if (x11Type is X11.Struct)
				return mDataTypeTranslations[x11Type];
			else if (x11Type is X11.XidOriginalType)
				return mDataTypeTranslations[x11Type];
			else if (x11Type is X11.XidUnion)
				return mDataTypeTranslations[x11Type];
			//else if (x11Type is X11.RequestType)
			//	return mDataTypeTranslations[x11Type];
			else
				throw new NotSupportedException();
		}

		public Cpp.IType ToCpp(X11.IType type)
		{
			IDataTypeTranslation<X11.IType, Cpp.IType> translation;

			if (mDataTypeTranslations.TryGetValue(type, out translation))
				return translation.CppType;

			if (mOverridenTypes.ContainsKey(type))
				return mOverridenTypes[type];

			if (type is X11.Primitive)
			{
				// Should have been handled by a translation.
				throw new InvalidOperationException();
			}
			else if (type is X11.TypeAlias)
				return ToCpp((X11.TypeAlias)type);
			else if (type is X11.Struct)
				return ToCpp((X11.Struct)type);
			else if (type is X11.XidType)
			{
				// Should have been handled by a translation.
				throw new InvalidOperationException();
			}
			else if (type is X11.RequestType)
				return ToCpp((X11.RequestType)type);
			else
				throw new NotSupportedException();
		}

		private Cpp.IType ToCpp(X11.TypeAlias x11)
		{
			return mMiscTypes[x11];
		}

		private Cpp.IType ToCpp(X11.Struct x11)
		{
			return mMiscTypes[x11];
		}

		private Cpp.IType ToCpp(X11.RequestType x11)
		{
			return mRequestTypes[x11];
		}

		internal Cpp.IType GetCppType(X11.List x11)
		{
			var elementType = x11.ElementType;

			if (elementType == X11.TypesByName["char"])
				return CppEnvironment.StdString;
			else if (elementType == X11.TypesByName["CHAR2B"])
				return CppEnvironment.StdU16String;
			else
				return CppEnvironment.StdVector.MakeInstance(ToCpp(elementType));
		}

		internal Cpp.Identifier GetCppId(X11.Structoid x11)
		{
			return x11.Name;
		}

		internal Cpp.Identifier GetCppId(X11.TypeAlias x11)
		{
			return FirstUpperRestLower(x11.Name);
		}

		internal Cpp.Identifier GetCppId(X11.XidType x11)
		{
			return FirstUpperRestLower(x11.Name);
		}

		private Cpp.Identifier GetCppId(X11.RequestType x11)
		{
			return x11.Name;
		}

		private Cpp.Identifier GetCppId(X11.EventType x11)
		{
			return x11.Name;
		}

		internal Cpp.Identifier GetCppPublicFieldId(string name)
		{
			return name.Split('_').Select((x) => FirstUpperRestLower(x)).Aggregate((x, y) => x + y);
		}

		internal Cpp.Identifier GetCppPrivateFieldId(string name)
		{
			return "m" + GetCppPublicFieldId(name);
		}
	}
}
