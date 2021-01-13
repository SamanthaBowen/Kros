#ifndef Unicorn_Core_Symbolic_Exporting_hpp
#define Unicorn_Core_Symbolic_Exporting_hpp

#include <boost/optional/optional.hpp>

#include <Unicorn/Utils/poly_any.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "detail/ExportingImpl.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Exporting
{
	struct InterfaceExportInfo
	{
		Utils::Id Id;
	};

	struct NamespaceExportInfo
	{
		boost::optional<Utils::Text::utf8> Name;

		inline NamespaceExportInfo(boost::optional<Utils::Text::utf8> &&name) :
			Name(std::move(name))
		{
		}
	};

	enum class FunctionType
	{
		Function,
		SelfMutator,
		Procedure
	};

	enum class ArgType
	{
		Curry,
		Struct
	};

	struct FunctionExportInfo
	{
		Utils::Text::utf8 Name;
		FunctionType Type;
		ArgType ArgType;
	};

	class InterfaceBuilder;
	class NamespaceBuilder;

	class SymbolBuilder
	{
		friend class Exporting::InterfaceBuilder;
		friend class Exporting::NamespaceBuilder;

		public:
			virtual ~SymbolBuilder() = default;
		protected:
			Utils::Text::utf8 Name;

			SymbolBuilder(const Utils::Text::utf8 &name);
			SymbolBuilder(Utils::Text::utf8 &&name);

			Symbol BuildSymbol(Symbol supersymbol);
		private:
			virtual SymbolicObject BuildObject(Namespace container, Symbol symbol) = 0;
	};

	template <typename F>
	class FunctionBuilder;

	template <typename Return, typename... Args>
	class FunctionBuilder<Return(&)(Args...)> :
		public SymbolBuilder
	{
		protected:
			Return (&Function)(Args...);
			FunctionType Type;
			ArgType ArgType;

			FunctionBuilder(Return &function(Args...), const FunctionExportInfo &info) :
				SymbolBuilder(info.Name),
				Function(function),
				Type(info.Type),
				ArgType(info.ArgType)
			{
			}
		private:
			virtual SymbolicObject BuildObject(Namespace container, Symbol symbol) override
			{
				switch (Type)
				{
					case FunctionType::Function:
						switch (ArgType)
						{
							case ArgType::Curry:
								return SymbolizeCurry(Function);
							case ArgType::Struct:
								// TODO:
								break;
						}
						break;
					case FunctionType::SelfMutator:
					case FunctionType::Procedure:
						// TODO:
						break;
				}
			}
	};

	class NamespaceBuilder :
		public SymbolBuilder
	{
		friend class InterfaceBuilder;

		private:
			std::vector<std::unique_ptr<SymbolBuilder>> mMembers;
		public:
			NamespaceBuilder &AddNamespace(Utils::Text::utf8 &&namespaceName, const NamespaceExportInfo &info);

			template <typename T>
			void ExportType(/* TODO: TypeExportInfo info */)
			{
				// TODO:
			}

			template <typename R, typename Arg>
			void ExportFunction(const Namespace &container, R (*func)(Arg)/*, TODO: FunctionExportInfo info */)
			{
				// TODO:
			}
		protected:
			NamespaceBuilder(Utils::Text::utf8 &&namespaceName, const NamespaceExportInfo &info);

			Namespace BuildNamespace(Namespace container, Symbol symbol);
		private:
			virtual SymbolicObject BuildObject(Namespace container, Symbol symbol);
	};

	class InterfaceBuilder :
		public NamespaceBuilder
	{
		public:
			InterfaceBuilder(Utils::Text::utf8 &&namespaceName, const InterfaceExportInfo &info);

			std::shared_ptr<Interface> Build();
		private:
			boost::uuids::uuid Uuid;
	};
}
}
}
}

#endif
