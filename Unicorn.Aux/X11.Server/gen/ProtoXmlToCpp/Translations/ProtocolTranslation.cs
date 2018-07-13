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

		private Dictionary<X11.IType, Cpp.IType> mPrimitiveTypes = new Dictionary<X11.IType, Cpp.IType>();
		private Dictionary<X11.IType, Cpp.IType> mOverridenTypes = new Dictionary<X11.IType, Cpp.IType>();
		private Dictionary<X11.XidType, Cpp.IType> mXidTypes = new Dictionary<X11.XidType, Cpp.IType>();
		private Dictionary<X11.RequestType, Cpp.IType> mRequestTypes = new Dictionary<X11.RequestType, Cpp.IType>();
		private Dictionary<X11.IType, Cpp.IType> mMiscTypes = new Dictionary<X11.IType, Cpp.IType>();

		public X11.Protocol X11 { get; private set; }
		public Cpp.Environment CppEnvironment { get; private set; } = new Cpp.Environment();
		public Cpp.Namespace Cpp { get; private set; }
		public Cpp.Namespace CppProtocolNamespace { get; private set; }
		public Cpp.GlobalClass CppRequestClass { get; private set; }
		public Cpp.GlobalClass CppReplyClass { get; private set; }
		public Cpp.GlobalEnum CppMajorOpcode { get; private set; }
		public Cpp.GlobalFunction CppMajorOpcodeToString { get; private set; }
		public Cpp.GlobalEnum CppResponseType { get; private set; }
		public Cpp.GlobalFunction CppResponseTypeToString { get; private set; }

		public ProtocolTranslation(X11.Protocol x11)
		{
			X11 = x11;

			AddX11Primitive(x11.TypesByName["void"], CppEnvironment.Uint8);
			AddX11Primitive(x11.TypesByName["char"], CppEnvironment.Char);
			AddX11Primitive(x11.TypesByName["CHAR2B"], CppEnvironment.Char16);
			AddX11Primitive(x11.TypesByName["BOOL"], CppEnvironment.Bool);
			AddX11Primitive(x11.TypesByName["BYTE"], CppEnvironment.Uint8);
			AddX11Primitive(x11.TypesByName["INT8"], CppEnvironment.Int8);
			AddX11Primitive(x11.TypesByName["INT16"], CppEnvironment.Int16);
			AddX11Primitive(x11.TypesByName["INT32"], CppEnvironment.Int32);
			AddX11Primitive(x11.TypesByName["CARD8"], CppEnvironment.Uint8);
			AddX11Primitive(x11.TypesByName["CARD16"], CppEnvironment.Uint16);
			AddX11Primitive(x11.TypesByName["CARD32"], CppEnvironment.Uint32);

			AddOverride(x11.TypesByName["BOOL32"], CppEnvironment.Bool);
			AddOverride(x11.TypesByName["STR"], CppEnvironment.StdString);

			Cpp = new Cpp.Namespace("Unicorn").Define().CreateNamespace("Aux").Define().CreateNamespace("X11");
			Cpp.Define();
			CppProtocolNamespace = Cpp.Definition.CreateNamespace("Protocol");
			CppProtocolNamespace.Define();
			CppRequestClass = CppProtocolNamespace.Definition.CreateClass("Request");
			CppRequestClass.Define();
			CppReplyClass = CppProtocolNamespace.Definition.CreateClass("Reply");
			CppReplyClass.Define();

			TranslateRegularTypes();

			foreach (var requestType in X11.RequestTypes)
				TranslateType(requestType);

			TranslateMajorOpcodeEnum();
			TranslateResponseTypeEnum();
		}

		private void AddX11Primitive(X11.IType x11, Cpp.IType cpp)
		{
			mPrimitiveTypes.Add(x11, cpp);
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

		private Cpp.IType TranslateType(X11.IType type)
		{
			if (type is X11.TypeAlias)
				return TranslateType((X11.TypeAlias)type);
			else if (type is X11.Struct)
				return TranslateType((X11.Struct)type);
			else if (type is X11.XidOriginalType)
				return TranslateType((X11.XidOriginalType)type);
			else if (type is X11.XidUnion)
				return TranslateType((X11.XidUnion)type);
			else
			{
				// TODO: Renable
				return null;
				//throw new NotSupportedException();
			}
		}

		private Cpp.IType TranslateType(X11.TypeAlias x11)
		{
			var cpp = new AliasTranslation(this, x11).Cpp;
			mMiscTypes.Add(x11, cpp);

			return cpp;
		}

		private Cpp.GlobalClass TranslateType(X11.Struct x11)
		{
			var cpp = new StructTranslation(this, x11).CppType;
			mMiscTypes.Add(x11, cpp);

			return cpp;
		}

		private Cpp.GlobalClass TranslateType(X11.XidOriginalType x11)
		{
			var cpp = Cpp.Definition.CreateClass(GetCppId(x11));
			mXidTypes.Add(x11, cpp);

			return cpp;
		}

		private Cpp.GlobalClass TranslateType(X11.XidUnion x11)
		{
			var cpp = Cpp.Definition.CreateClass(GetCppId(x11));
			mXidTypes.Add(x11, cpp);

			return cpp;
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
						CppEnvironment.Uint8.Construct(obj.Refer()).MakeLessThanOrEquals(127),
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
			var enumCpp = Cpp.Definition.CreateEnumClass(enumName, CppEnvironment.GetEnumAutoUnderlyingType(values.Min((x) => x.Value), values.Max((x) => x.Value)));
			enumCpp.Define(values.OrderBy((x) => x.Value));

			toString =
				Cpp.Definition.CreateFunction("to_string", CppEnvironment.StdString);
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

		public Cpp.IType ToCpp(X11.IType type)
		{
			if (mOverridenTypes.ContainsKey(type))
				return mOverridenTypes[type];

			if (type is X11.Primitive)
				return ToCpp((X11.Primitive)type);
			else if (type is X11.TypeAlias)
				return ToCpp((X11.TypeAlias)type);
			else if (type is X11.Struct)
				return ToCpp((X11.Struct)type);
			else if (type is X11.XidOriginalType)
				return ToCpp((X11.XidOriginalType)type);
			else if (type is X11.XidUnion)
				return ToCpp((X11.XidUnion)type);
			else if (type is X11.RequestType)
				return ToCpp((X11.RequestType)type);
			else
				throw new NotSupportedException();
		}

		private Cpp.IType ToCpp(X11.Primitive x11)
		{
			return mPrimitiveTypes[x11];
		}

		private Cpp.IType ToCpp(X11.TypeAlias x11)
		{
			return mMiscTypes[x11];
		}

		private Cpp.IType ToCpp(X11.Struct x11)
		{
			return mMiscTypes[x11];
		}

		private Cpp.IType ToCpp(X11.XidOriginalType x11)
		{
			return mXidTypes[x11].MakePointerType();
		}

		private Cpp.IType ToCpp(X11.XidUnion x11)
		{
			return mXidTypes[x11].MakePointerType();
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

		private Cpp.Identifier GetCppId(X11.XidType x11)
		{
			return FirstUpperRestLower(x11.Name);
		}

		private Cpp.Identifier GetCppId(X11.XidUnion x11)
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
