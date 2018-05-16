#ifndef Unicorn_Core_Symbolic_SymbolicObject_hpp
#define Unicorn_Core_Symbolic_SymbolicObject_hpp

#include <set>
#include <unordered_set>
#include <variant>

#include <boost/container/map.hpp>
#include <boost/container/set.hpp>
#include <boost/container/vector.hpp>
#include <boost/endian/conversion.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Symbol.hpp"
#include "SymbolicCanonical.hpp"
#include "SymbolicStruct.hpp"
#include "Exceptions/BadSymbolicCast.hpp"

// TODO: #include "Unicorn/Core/RemoteObject.hpp"

#include "detail/SymbolicObject.hpp"
#include "Interop/Port.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	namespace detail
	{
		template <typename T> struct ValueTryGetter { bool operator()(const SymbolicObject &obj, T &out) const; };

		template <> struct ValueTryGetter<SymbolicObject> { bool operator()(const SymbolicObject &obj, SymbolicObject &out) const; };

		template <> struct ValueTryGetter<std::monostate> { bool operator()(const SymbolicObject &obj, std::monostate &out) const; };
		template <> struct ValueTryGetter<std::nullptr_t> { bool operator()(const SymbolicObject &obj, std::nullptr_t &out) const; };
		template <> struct ValueTryGetter<void> { bool operator()(const SymbolicObject &obj) const; };
		template <> struct ValueTryGetter<bool> { bool operator()(const SymbolicObject &obj, bool &out) const; };
		template <> struct ValueTryGetter<int64_t> { bool operator()(const SymbolicObject &obj, int64_t &out) const; };
		template <> struct ValueTryGetter<uint64_t> { bool operator()(const SymbolicObject &obj, uint64_t &out) const; };
		template <> struct ValueTryGetter<double> { bool operator()(const SymbolicObject &obj, double &out) const; };
		template <typename T, size_t L> struct ValueTryGetter<std::array<T, L>> { bool operator()(const SymbolicObject &obj, std::array<T, L> &out) const; };
		template <typename T> struct ValueTryGetter<std::vector<T>> { bool operator()(const SymbolicObject &obj, std::vector<T> &out) const; };
		template <typename T> struct ValueTryGetter<std::set<T>> { bool operator()(const SymbolicObject &obj, std::set<T> &out) const; };
		template <typename T> struct ValueTryGetter<std::unordered_set<T>> { bool operator()(const SymbolicObject &obj, std::unordered_set<T> &out) const; };
		template <> struct ValueTryGetter<SymbolicStruct> { bool operator()(const SymbolicObject &obj, SymbolicStruct &out) const; };
		template <> struct ValueTryGetter<Namespace> { bool operator()(const SymbolicObject &obj, Namespace &out) const; };
		template <> struct ValueTryGetter<Function> { bool operator()(const SymbolicObject &obj, Function &out) const; };
		template <> struct ValueTryGetter<Procedure> { bool operator()(const SymbolicObject &obj, Procedure &out) const; };

		// TODO: Implement remaining.
		template <> struct ValueTryGetter<Utils::Text::utf8> { bool operator()(const SymbolicObject &obj, Utils::Text::utf8) const; };
		template <> struct ValueTryGetter<Symbol> { bool operator()(const SymbolicObject &obj, Symbol &out) const; };
		template <> struct ValueTryGetter<Utils::poly_any<Expressions::Expression>> { bool operator()(const SymbolicObject &obj, Utils::poly_any<Expressions::Expression> &out) const; };
		template <> struct ValueTryGetter<SymbolicCanonical> { bool operator()(const SymbolicObject &obj, SymbolicCanonical &out) const; };
		template <> struct ValueTryGetter<std::shared_ptr<RemoteObject>> { bool operator()(const SymbolicObject &obj, std::shared_ptr<RemoteObject> &out) const; };
	}

	template <typename T>
	inline bool detail::ValueTryGetter<T>::operator()(const SymbolicObject &obj, T &out) const
	{
		return Interop::PortType<T>::TryLocalize(obj, Interop::InteropFlags(), out);
	}

	inline bool detail::ValueTryGetter<SymbolicObject>::operator()(const SymbolicObject &obj, SymbolicObject &out) const
	{
		out = obj;
		return true;
	}

	template <typename T, size_t L>
	bool detail::ValueTryGetter<std::array<T, L>>::operator()(const SymbolicObject &obj, std::array<T, L> &out) const
	{
		switch (obj.GetCatagory())
		{
			case SymbolicObject::Category::Array:
			{
				const auto &objAsArray = obj.Get<SymbolicObject::Category::Array>();

				if (objAsArray.size() != L)
					return false;
				else
				{
					out = std::array<T, L>(objAsArray.begin(), objAsArray.end());
					return true;
				}
			}
			default:
				return false;
		}
	}

	template <typename T>
	bool detail::ValueTryGetter<std::vector<T>>::operator()(const SymbolicObject &obj, std::vector<T> &out) const
	{
		switch (obj.GetCatagory())
		{
			case SymbolicObject::Category::Array:
			{
				const auto &objAsArray = obj.Get<SymbolicObject::Category::Array>();
				out = std::vector<T>(objAsArray.begin(), objAsArray.end());
				return true;
			}
			case SymbolicObject::Category::List:
			{
				const auto &objAsList = obj.Get<SymbolicObject::Category::List>();
				out = std::vector<T>(objAsList.begin(), objAsList.end());
				return true;
			}
			default:
				return false;
		}
	}

	template <typename T>
	bool detail::ValueTryGetter<std::set<T>>::operator()(const SymbolicObject &obj, std::set<T> &out) const
	{
		switch (obj.GetCatagory())
		{
			case SymbolicObject::Category::Set:
			{
				const auto &objAsSet = obj.Get<SymbolicObject::Category::Set>();
				out = std::set<T>(objAsSet.begin(), objAsSet.end());
				return true;
			}
			default:
				return false;
		}
	}

	template <typename T>
	bool detail::ValueTryGetter<std::unordered_set<T>>::operator()(const SymbolicObject &obj, std::unordered_set<T> &out) const
	{
		switch (obj.GetCatagory())
		{
			case SymbolicObject::Category::Set:
			{
				const auto &objAsSet = obj.Get<SymbolicObject::Category::Set>();
				out = std::unordered_set<T>(objAsSet.begin(), objAsSet.end());
				return true;
			}
			default:
				return false;
		}
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(T obj) :
		SymbolicObject(Interop::PortType<T>::Symbolize(obj, Interop::InteropFlags()))
	{
	}

	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const std::array<T, L> &obj) :
		mVariant(std::in_place_index<size_t(Category::Array)>, boost::container::vector<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T, size_t L>
	inline SymbolicObject::SymbolicObject(const T (&obj)[L]) :
		mVariant(std::in_place_index<size_t(Category::Array)>, boost::container::vector<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const PseudoArray<std::vector<T>> &obj) :
		mVariant
		(
			std::in_place_index<size_t(Category::Array)>,
			boost::container::vector<SymbolicObject>
			(
				static_cast<const std::vector<T> &>(obj).begin(),
				static_cast<const std::vector<T> &>(obj).end()
			)
		)
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::vector<T> &obj) :
		mVariant(std::in_place_index<size_t(Category::List)>, boost::container::vector<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::set<T> &obj) :
		mVariant(std::in_place_index<size_t(Category::Set)>, boost::container::set<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T>
	inline SymbolicObject::SymbolicObject(const std::unordered_set<T> &obj) :
		mVariant(std::in_place_index<size_t(Category::Set)>, boost::container::set<SymbolicObject>(obj.begin(), obj.end()))
	{
	}

	template <typename T>
	inline bool SymbolicObject::TryGet(T &out) const
	{
		return detail::ValueTryGetter<T>()(*this, out);
	}

	template <typename T>
	inline T SymbolicObject::Get() const
	{
		T out;

		if (TryGet<T>(out))
			return out;
		else
			throw BadSymbolicCast("Unable to convert object to desired local type.");

		// TODO: Throw a more helpful exception using Interop::PortType<T>::expression() for error text.
	}
}
}
}

#endif
