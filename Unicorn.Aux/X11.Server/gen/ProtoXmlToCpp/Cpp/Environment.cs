using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Environment
	{
		public readonly Type Char = new QualifiedType("char");
		public readonly Type Char16 = new QualifiedType("char16_t");
		public readonly Type Bool = new QualifiedType("bool");
		public readonly Type Int8 = new QualifiedType("int8_t");
		public readonly Type Int16 = new QualifiedType("int16_t");
		public readonly Type Int32 = new QualifiedType("int32_t");
		public readonly Type Int64 = new QualifiedType("int64_t");
		public readonly Type Uint8 = new QualifiedType("uint8_t");
		public readonly Type Uint16 = new QualifiedType("uint16_t");
		public readonly Type Uint32 = new QualifiedType("uint32_t");
		public readonly Type Uint64 = new QualifiedType("uint64_t");

		public readonly Type Std = new QualifiedType("std");
		public readonly Type StdString;
		public readonly Type StdU16String;
		public readonly Type StdU32String;
		public readonly QualifiedIdentifier StdVector;
		public readonly QualifiedIdentifier StdOptional;
		public readonly QualifiedIdentifier StdSharedPtr;

		public Environment()
		{
			StdString = new QualifiedType(Std, "string");
			StdU16String = new QualifiedType(Std, "u16string");
			StdU32String = new QualifiedType(Std, "u32string");

			StdVector = Std.IdentifyInside("vector");
			StdOptional = Std.IdentifyInside("optional");
			StdSharedPtr = Std.IdentifyInside("shared_ptr");
		}

		public Type GetEnumAutoUnderlyingType(int min, int max)
		{
			return GetEnumAutoUnderlyingType((long)min, (ulong)max);
		}

		public Type GetEnumAutoUnderlyingType(long min, ulong max)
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
