using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class DeclarationUtilities
	{
		public static TMemberClassDeclaration CreateClass
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, ClassType classType
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
			where TMemberFunctionDeclaration : IMemberFunctionDeclaration
		{
			return definition.CreateClass(identifier, classType, Accessibility.Default);
		}

		public static TMemberClassDeclaration CreateClass
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, Accessibility accessibility = Accessibility.Default
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
			where TMemberFunctionDeclaration : IMemberFunctionDeclaration
		{
			return definition.CreateClass(identifier, ClassType.Class, accessibility);
		}

		public static TMemberClassDeclaration CreateStruct
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, Accessibility accessibility = Accessibility.Default
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
			where TMemberFunctionDeclaration : IMemberFunctionDeclaration
		{
			return definition.CreateClass(identifier, ClassType.Struct, accessibility);
		}

		public static TMemberEnumDeclaration CreateEnum
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, bool isEnumClass, IType underlyingType
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
		{
			return definition.CreateEnum(identifier, isEnumClass, underlyingType, Accessibility.Default);
		}

		public static TMemberEnumDeclaration CreateEnum
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, bool isEnumClass, Accessibility accessibility
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
		{
			return definition.CreateEnum(identifier, isEnumClass, null, accessibility);
		}

		public static TMemberEnumDeclaration CreateEnumClass
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, IType underlyingType, Accessibility accessibility = Accessibility.Default
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
			where TMemberFunctionDeclaration : IMemberFunctionDeclaration
		{
			return definition.CreateEnum(identifier, true, underlyingType, accessibility);
		}

		public static IMemberEnumDeclaration CreateEnum
		(
			this IClassDefinition definition,
			Identifier identifier, bool isEnumClass, IType underlyingType
		)
		{
			return definition.CreateEnum(identifier, isEnumClass, underlyingType, Accessibility.Default);
		}

		public static IMemberEnumDeclaration CreateEnum
		(
			this IClassDefinition definition,
			Identifier identifier, bool isEnumClass, Accessibility accessibility
		)
		{
			return definition.CreateEnum(identifier, isEnumClass, null, accessibility);
		}

		public static IMemberEnumDeclaration CreateEnumClass
		(
			this IClassDefinition definition,
			Identifier identifier, IType underlyingType, Accessibility accessibility = Accessibility.Default
		)
		{
			return definition.CreateEnum(identifier, true, underlyingType, accessibility);
		}

		public static TMemberVariableDeclaration CreateVariable
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, IType type, Accessibility accessibility
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
			where TMemberFunctionDeclaration : IMemberFunctionDeclaration
		{
			return definition.CreateVariable(identifier, type, false, accessibility);
		}

		public static TMemberVariableDeclaration CreateVariable
		<
			TMemberClassDeclaration,
			TMemberEnumDeclaration,
			TMemberVariableDeclaration,
			TMemberFunctionDeclaration
		>
		(
			this
			IClassDefinition
			<
				TMemberClassDeclaration,
				TMemberEnumDeclaration,
				TMemberVariableDeclaration,
				TMemberFunctionDeclaration
			>
			definition,
			Identifier identifier, IType type, bool isStatic
		)
			where TMemberClassDeclaration : IMemberClassDeclaration
			where TMemberVariableDeclaration : IMemberVariableDeclaration
		{
			return definition.CreateVariable(identifier, type, isStatic, Accessibility.Default);
		}

		public static IMemberVariableDeclaration CreateVariable(this IClassDefinition definition, Identifier identifier, IType type, Accessibility accessibility = Accessibility.Default)
		{
			return definition.CreateVariable(identifier, type, false, accessibility);
		}

		public static IMemberVariableDeclaration CreateVariable(this IClassDefinition definition, Identifier identifier, IType type, bool isStatic)
		{
			return definition.CreateVariable(identifier, type, isStatic, Accessibility.Default);
		}

		public static F CreateFunction<C, E, V, F>
		(
			this IClassDefinition<C, E, V, F> definition,
			Identifier identifier, IType returnType, bool isStatic
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
		{
			return definition.CreateFunction(identifier, returnType, isStatic, Accessibility.Default);
		}

		public static F CreateFunction<C, E, V, F>
		(
			this IClassDefinition<C, E, V, F> definition,
			Identifier identifier, IType returnType, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
		{
			return definition.CreateFunction(identifier, returnType, false, accessibility);
		}

		public static F CreateFunction<C, E, V, F>
		(
			this IClassDefinition<C, E, V, F> definition,
			Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters, bool isStatic, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
		{
			var def = definition.CreateFunction(identifier, returnType, isStatic, accessibility);

			def.AddParameters(parameters);
			return def;
		}

		public static F CreateFunction<C, E, V, F>
		(
			this IClassDefinition<C, E, V, F> definition,
			Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
		{
			return CreateFunction(definition, identifier, returnType, parameters, false, accessibility);
		}
	}
}
