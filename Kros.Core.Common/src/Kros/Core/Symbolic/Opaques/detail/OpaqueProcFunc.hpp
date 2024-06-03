#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueProcFunc_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueProcFunc_hpp

#include <functional>
#include <memory>
#include <Kros/Utils/move_only_function.hpp>

namespace Kros::Core
{
	class Object;
	class Opaque;
	class OpaqueClass;

	namespace detail
	{
		class OpaqueClassImpl;
		class OpaqueProcFuncImpl;

		template <typename T, typename Enabled>
		struct Serializer;

		template <typename T, typename Enabled>
		struct SymbolicTraits;

		template <typename F>
		class OpaqueProcFuncExport;
	}

	class OpaqueProcFunc
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueProcFuncImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		template <typename T, typename Enabled>
		friend struct detail::SymbolicTraits;

		public:
			static OpaqueClass symbolic_type();

			template <typename R, typename... Args>
			static auto ExportCurriedProcedure(R (*implementation)(Args...)) -> typename detail::OpaqueProcFuncExport<R (Args...)>::curried_procedure_result_type;

			template <typename R, typename This, typename... Args>
			static auto ExportCurriedProcedure(R (This::*implementation)(Args...)) -> typename detail::OpaqueProcFuncExport<R (This, Args...)>::curried_procedure_result_type;

			template <typename R, typename This, typename... Args>
			static auto ExportCurriedProcedure(R (This::*implementation)(Args...) const) -> typename detail::OpaqueProcFuncExport<R (This, Args...)>::curried_procedure_result_type;

			template <typename F>
			static auto ExportCurriedProcedure(std::function<F> implementation) -> typename detail::OpaqueProcFuncExport<F>::curried_procedure_result_type;

			// TODO: Support Move Only Functions
			//template <typename F>
			//static auto ExportCurriedProcedure(Utils::move_only_function<F> implementation) -> typename detail::OpaqueProcFuncExport<F>::curried_procedure_result_type;

			explicit OpaqueProcFunc(std::function<Object(const Object&)> implementation);

			template <typename R, typename Arg>
			explicit OpaqueProcFunc(std::function<R(Arg)> implementation);

			template <typename R, typename Arg>
			explicit OpaqueProcFunc(R (*implementation)(Arg));

			template <typename R, typename This>
			explicit OpaqueProcFunc(R (This::*implementation)());

			template <typename R, typename This>
			explicit OpaqueProcFunc(R (This::*implementation)() const);

			~OpaqueProcFunc();

			operator std::shared_ptr<Opaque>() const;
			operator Object() const;

			bool operator ==(const OpaqueProcFunc& rhs) const;
			bool operator !=(const OpaqueProcFunc& rhs) const;

			Object operator ()(const Object& argument) const;

			size_t hash_code() const;
			std::string to_string() const;

			Object ApplyAndInvoke(const Object& argument) const;
		private:
			std::shared_ptr<detail::OpaqueProcFuncImpl> mImpl;

			OpaqueProcFunc(std::shared_ptr<detail::OpaqueProcFuncImpl> impl);
	};

	inline bool OpaqueProcFunc::operator ==(const OpaqueProcFunc& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueProcFunc::operator !=(const OpaqueProcFunc& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueProcFunc::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueProcFuncImpl>>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueProcFunc>
	{
		inline size_t operator ()(const Kros::Core::OpaqueProcFunc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
