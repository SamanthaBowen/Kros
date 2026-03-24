/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class ClassDeclarationUtilities
	{
		public static C CreateClass<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, ClassType classType
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateClass(identifier, classType, Accessibility.Default);
		}

		public static C CreateClass<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateClass(identifier, ClassType.Class, accessibility);
		}

		public static C CreateStruct<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateClass(identifier, ClassType.Struct, accessibility);
		}

		public static E CreateEnum<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, bool isEnumClass, IType underlyingType
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateEnum(identifier, isEnumClass, underlyingType, Accessibility.Default);
		}

		public static E CreateEnum<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, bool isEnumClass, Accessibility accessibility
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateEnum(identifier, isEnumClass, null, accessibility);
		}

		public static E CreateEnumClass<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, IType underlyingType, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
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

		public static V CreateVariable<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, IType type, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateVariable(identifier, type, false, accessibility);
		}

		public static V CreateVariable<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, IType type, bool isStatic
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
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

		public static F CreateFunction<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, IType returnType, bool isStatic
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateFunction(identifier, returnType, isStatic, Accessibility.Default);
		}

		public static F CreateFunction<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, IType returnType, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return definition.CreateFunction(identifier, returnType, false, accessibility);
		}

		public static F CreateFunction<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters, bool isStatic, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			var def = definition.CreateFunction(identifier, returnType, isStatic, accessibility);

			def.AddParameters(parameters);
			return def;
		}

		public static F CreateFunction<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters, Accessibility accessibility = Accessibility.Default
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return CreateFunction(definition, identifier, returnType, parameters, false, accessibility);
		}

		public static F CreateFunction<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, bool isStatic, Accessibility accessibility,
			IType returnType,
			params KeyValuePair<Identifier, IType>[] parameters
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return
				definition.CreateFunction
				(
					identifier, returnType, (IEnumerable<KeyValuePair<Identifier, IType>>)parameters,
					isStatic, accessibility
 				);
		}

		public static F CreateFunction<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier,
			IType returnType,
			params KeyValuePair<Identifier, IType>[] parameters
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return
				definition.CreateFunction
				(
					identifier, returnType, (IEnumerable<KeyValuePair<Identifier, IType>>)parameters,
					false, Accessibility.Default
 				);
		}

		public static FT CreateFunctionTemplate<C, E, V, F, FT, FG>
		(
			this IClassDefinition<C, E, V, F, FT, FG> definition,
			Identifier identifier, bool isStatic, Accessibility accessibility,
			params KeyValuePair<Identifier, ITemplateParameterType>[] templateParameters
		)
			where C : IMemberClassDeclaration
			where E : IMemberEnumDeclaration
			where V : IMemberVariableDeclaration
			where F : IMemberFunctionDeclaration
			where FT : IMemberFunctionTemplateDeclaration
			where FG : IMemberFunctionDeclarationGroup
		{
			return
				definition.CreateFunctionTemplate
				(
					identifier, (IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>>)templateParameters,
					isStatic, accessibility
 				);
		}
	}
}
