using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Environment
	{
		public readonly IType Void = new Primitive("void");
		public readonly IType Char = new Primitive("char");
		public readonly IType Char16 = new Primitive("char16_t");
		public readonly IType Bool = new Primitive("bool");
		public readonly IType Int8 = new Primitive("int8_t");
		public readonly IType Int16 = new Primitive("int16_t");
		public readonly IType Int32 = new Primitive("int32_t");
		public readonly IType Int64 = new Primitive("int64_t");
		public readonly IType Uint8 = new Primitive("uint8_t");
		public readonly IType Uint16 = new Primitive("uint16_t");
		public readonly IType Uint32 = new Primitive("uint32_t");
		public readonly IType Uint64 = new Primitive("uint64_t");

		public readonly IType Int = new Primitive("int");

		public readonly Namespace Std = new Namespace("std");

		// <string>
		public readonly IClass StdString;
		public readonly IClass StdU16String;
		public readonly IClass StdU32String;
		public readonly GlobalFunctionGroup StdToString;

		public readonly IClassTemplate StdVector;
		public readonly IClassTemplate StdOptional;
		public readonly IClassTemplate StdSharedPtr;

		public Environment()
		{
			Std.Define();

			StdString = Std.Definition.CreateClass("string");
			StdU16String = Std.Definition.CreateClass("u16string");
			StdU32String = Std.Definition.CreateClass("u32string");

			Std.Definition.CreateFunction("to_string", StdString).AddParameter("value", Int);
			StdToString = Std.GetFunctionGroup("to_string");

			StdVector = Std.Definition.CreateClassTemplate("vector");
			StdOptional = Std.Definition.CreateClassTemplate("optional");
			StdSharedPtr = Std.Definition.CreateClassTemplate("shared_ptr");
		}

		public IType GetEnumAutoUnderlyingType(int min, int max)
		{
			return GetEnumAutoUnderlyingType((long)min, (ulong)max);
		}

		public IType GetEnumAutoUnderlyingType(long min, ulong max)
		{
			if (min < 0)
			{
				if (max > System.Int64.MaxValue)
					throw new ArgumentOutOfRangeException();
				else if (max > System.Int32.MaxValue)
					return Int64;
				else if (max > (ulong)System.Int16.MaxValue)
					return Int32;
				else if (max > (ulong)System.SByte.MaxValue)
					return Int16;
				else
					return Int8;
			}
			else
			{
				if (max > System.UInt64.MaxValue)
					throw new ArgumentOutOfRangeException();
				else if (max > System.UInt32.MaxValue)
					return Uint64;
				else if (max > System.UInt16.MaxValue)
					return Uint32;
				else if (max > System.Byte.MaxValue)
					return Uint16;
				else
					return Uint8;
			}
		}
	}
}
