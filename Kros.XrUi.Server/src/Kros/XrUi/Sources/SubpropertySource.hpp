/*
	Kros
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

#ifndef Kros_XrUi_Sources_SubpropertySource_hpp
#define Kros_XrUi_Sources_SubpropertySource_hpp

#include <functional>
#include <Kros/Utils/deref.hpp>

#include "Source.hpp"

namespace Kros::XrUi::Sources
{
	//! \brief A Source that contains functions to handle reading and writing a member of an object from another Source.
	template <typename Object, typename Member>
	class SubpropertySource :
		public Source<Member>
	{
		private:
			using PropertyValueChangedEvent = typename boost::signals2::signal<void (const Member &oldValue, const Member &newValue)>;
			using PropertyValueChangedHandler = typename PropertyValueChangedEvent::slot_type;
			using AddValueChangedHandlerFunction = typename boost::signals2::connection(const Object &obj, const PropertyValueChangedHandler &handler);

			static boost::signals2::connection Noop(const Object &obj, const PropertyValueChangedHandler &handler)
			{
				return boost::signals2::connection();
			}

			static std::function<Member(const Object &obj)> MakeGetter(std::nullptr_t getter)
			{
				return getter;
			}

			static std::function<Member(const Object &obj)> MakeGetter(std::function<Member(const Object &obj)> getter)
			{
				return std::move(getter);
			}

			template <typename M>
			static std::function<Member(const Object &obj)> MakeGetter(M (Utils::derefed_t<Object>::*getter)())
			{
				if (getter)
					return [getter](auto &&obj) { return (Utils::deref(obj).*getter)(); };
				else
					return nullptr;
			}

			template <typename M>
			static std::function<Member(const Object &obj)> MakeGetter(M (Utils::derefed_t<Object>::*getter)() const)
			{
				if (getter)
					return [getter](auto &&obj) { return (Utils::deref(obj).*getter)(); };
				else
					return nullptr;
			}

			static std::function<void(const Object &obj, const Member &value)> MakeSetter(std::nullptr_t setter)
			{
				return setter;
			}

			static std::function<void(const Object &obj, const Member &value)> MakeSetter(std::function<void(const Object &obj, const Member &value)> setter)
			{
				return std::move(setter);
			}

			template <typename M>
			static std::function<void(const Object &obj, const Member &value)> MakeSetter(void (Utils::derefed_t<Object>::*setter)(M))
			{
				if (setter)
					return [setter](auto &&obj, const Member &value) { return (Utils::deref(obj).*setter)(value); };
				else
					return nullptr;
			}

			static
			std::function<AddValueChangedHandlerFunction> MakeValueChangedHandlerAdder
			(std::nullptr_t valueChangedHandlerAdder)
			{
				return Noop;
			}

			static
			std::function<AddValueChangedHandlerFunction> MakeValueChangedHandlerAdder
			(std::function<AddValueChangedHandlerFunction> valueChangedHandlerAdder)
			{
				if (valueChangedHandlerAdder)
					return std::move(valueChangedHandlerAdder);
				else
					return Noop;
			}

			template <typename MH>
			static std::function<AddValueChangedHandlerFunction> MakeValueChangedHandlerAdder
			(boost::signals2::connection (Utils::derefed_t<Object>::*valueChangedHandlerAdder)(std::function<void(MH, MH)>))
			{
				if (valueChangedHandlerAdder)
					return
						[valueChangedHandlerAdder](auto &&obj, const PropertyValueChangedHandler &h)
						{
							if (Utils::is_notnull(obj))
								return (Utils::deref(obj).*valueChangedHandlerAdder)(h);
							else
								return boost::signals2::connection();
						};
				else
					return nullptr;
			}

			std::shared_ptr<Source<Object>> mObjectSource;
			boost::signals2::scoped_connection mObjectValueChangedConnection;

			std::function<bool(const Object &obj)> mCanGet;
			std::function<bool(const Object &obj)> mCanSet;
			std::function<Member(const Object &obj)> mGet;
			std::function<void(const Object &obj, const Member &value)> mSet;
			typename std::function<boost::signals2::connection(const Object &obj, const PropertyValueChangedHandler &handler)> mAddValueChangedHandler;

			boost::signals2::scoped_connection mMemberValueChangedConnection;
			typename Source<Member>::ValueChangedEvent mValueChanged;

			const std::optional<Member> TryGetValueImpl(const std::optional<Object> &obj)
			{
				if (obj && mGet && mCanGet(*obj))
					return mGet(*obj);
				else
					return std::nullopt;
			}

			void ConnectMemberValueChanged(const std::optional<Object> &obj)
			{
				if (obj)
				{
					mMemberValueChangedConnection =
						mAddValueChangedHandler(*obj, [this](const Member &o, const Member &n){ mValueChanged(o, n); });
				}
			}
		public:
			using ValueChangedHandler = PropertyValueChangedHandler;

			// TODO: Accept arguments for CanGet and CanSet functions.
			template <typename TGet, typename TSet, typename TAddValueChangedHandler, typename TIsObjectValid>
			SubpropertySource
			(
				std::shared_ptr<Source<Object>> objectSource,
				TGet &&get,
				TSet &&set,
				TAddValueChangedHandler &&addValueChangedHandler,
				TIsObjectValid &&isObjectValid
			);

			template <typename TGet, typename TSet>
			SubpropertySource
			(
				std::shared_ptr<Source<Object>> objectSource,
				TGet &&get,
				TSet &&set
			);

			virtual ~SubpropertySource() override = default;

			virtual bool CanGetValue() const override final
			{
				return mObjectSource->CanGetValue() && bool(mGet) && mCanGet(mObjectSource->GetValue());
			}

			virtual const Member GetValue() const override final
			{
				return mGet(mObjectSource->GetValue());
			}

			virtual const std::optional<Member> TryGetValue() const override final
			{
				if (CanGetValue())
					return mGet(mObjectSource->GetValue());
				else
					return std::nullopt;
			}

			virtual bool CanSetValue() const override final
			{
				return mObjectSource->CanGetValue() && bool(mSet) && mCanSet(mObjectSource->GetValue());
			}

			virtual void SetValue(const Member &value) override final
			{
				mSet(mObjectSource->GetValue(), value);
			}

			virtual bool TrySetValue(const Member &value) override final
			{
				if (CanSetValue())
				{
					mSet(mObjectSource->GetValue(), value);
					return true;
				}
				else
					return false;
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<Member>::ValueChangedHandler &handler) override
			{
				return mValueChanged.connect(handler);
			}
	};

	template <typename ObjectSource, typename Get, typename Set, typename AddValueChangedHandler>
	std::shared_ptr
	<
		SubpropertySource
		<
			typename ObjectSource::ValueType,
			std::decay_t<std::invoke_result_t<Get, const typename ObjectSource::ValueType &>>
		>
	>
	MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		Get &&get,
		Set &&set,
		AddValueChangedHandler &&addValueChangedHandler,
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared
			<
				SubpropertySource
				<
					typename ObjectSource::ValueType,
					std::decay_t<std::invoke_result_t<Get, const typename ObjectSource::ValueType &>>
				>
			>
			(
				objectSource,
				std::forward<Get>(get),
				std::forward<Set>(set),
				std::forward<AddValueChangedHandler>(addValueChangedHandler),
				isValid
			);
	}

	template <typename ObjectSource, typename MG, typename MS, typename MA>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)() const,
		void (Utils::derefed_t<typename ObjectSource::ValueType>::*set)(MS),
		boost::signals2::connection (Utils::derefed_t<typename ObjectSource::ValueType>::*addValueChangedHandler)(std::function<void(MA, MA)>),
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename ObjectSource, typename MG, typename MS, typename MA>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)(),
		void (Utils::derefed_t<typename ObjectSource::ValueType>::*set)(MS),
		boost::signals2::connection (Utils::derefed_t<typename ObjectSource::ValueType>::*addValueChangedHandler)(std::function<void(MA, MA)>),
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename ObjectSource, typename MG, typename MS>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)() const,
		void (Utils::derefed_t<typename ObjectSource::ValueType>::*set)(MS),
		std::nullptr_t addValueChangedHandler,
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename ObjectSource, typename MG, typename MS>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)(),
		void (Utils::derefed_t<typename ObjectSource::ValueType>::*set)(MS),
		std::nullptr_t addValueChangedHandler,
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename ObjectSource, typename MG, typename MA>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)() const,
		std::nullptr_t set,
		boost::signals2::connection (Utils::derefed_t<typename ObjectSource::ValueType>::*addValueChangedHandler)(std::function<void(MA, MA)>),
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename ObjectSource, typename MG, typename MA>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)(),
		std::nullptr_t set,
		boost::signals2::connection (Utils::derefed_t<typename ObjectSource::ValueType>::*addValueChangedHandler)(std::function<void(MA, MA)>),
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename ObjectSource, typename MG>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)() const,
		std::nullptr_t set,
		std::nullptr_t addValueChangedHandler,
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename ObjectSource, typename MG>
	std::shared_ptr<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>> MakeSubpropertySource
	(
		std::shared_ptr<ObjectSource> objectSource,
		MG (Utils::derefed_t<typename ObjectSource::ValueType>::*get)(),
		std::nullptr_t set,
		std::nullptr_t addValueChangedHandler,
		std::function<bool(const typename ObjectSource::ValueType &)> isValid = [](auto &&obj) { return Utils::is_notnull(obj); }
	)
	{
		return
			std::make_shared<SubpropertySource<typename ObjectSource::ValueType, std::decay_t<MG>>>
			(
				objectSource,
				get,
				set,
				addValueChangedHandler,
				isValid
			);
	}

	template <typename Object, typename Member>
	template <typename TGet, typename TSet, typename TAddValueChangedHandler, typename TIsObjectValid>
	inline SubpropertySource<Object, Member>::SubpropertySource
	(
		std::shared_ptr<Source<Object>> objectSource,
		TGet &&get,
		TSet &&set,
		TAddValueChangedHandler &&addValueChangedHandler,
		TIsObjectValid &&isObjectValid
	) :
		mObjectSource(std::move(objectSource)),
		mCanGet(isObjectValid),
		mCanSet(isObjectValid),
		mGet(SubpropertySource<Object, Member>::MakeGetter(std::forward<TGet>(get))),
		mSet(SubpropertySource<Object, Member>::MakeSetter(std::forward<TSet>(set))),
		mAddValueChangedHandler(MakeValueChangedHandlerAdder(std::forward<TAddValueChangedHandler>(addValueChangedHandler)))
	{
		if (mAddValueChangedHandler)
		{
			ConnectMemberValueChanged(mObjectSource->TryGetValue());

			mObjectValueChangedConnection =
				mObjectSource->AddValueChangedHandler
				(
					[this](const std::optional<Object> &o, const std::optional<Object> &n)
					{
						ConnectMemberValueChanged(n);
						mValueChanged(TryGetValueImpl(o), TryGetValueImpl(n));
					}
				);
		}
		else
		{
			mObjectValueChangedConnection =
				mObjectSource->AddValueChangedHandler
				(
					[this](const std::optional<Object> &o, const std::optional<Object> &n)
					{
						mValueChanged(TryGetValueImpl(o), TryGetValueImpl(n));
					}
				);
		}
	}

	template <typename Object, typename Member>
	template <typename TGet, typename TSet>
	inline SubpropertySource<Object, Member>::SubpropertySource
	(
		std::shared_ptr<Source<Object>> objectSource,
		TGet &&get,
		TSet &&set
	) :
		SubpropertySource
		(
			std::move(objectSource),
			std::forward<TGet>(get),
			std::forward<TSet>(set),
			nullptr,
			[](auto &&obj) { return Utils::is_notnull(obj); }
		)
	{
	}
}

#endif
