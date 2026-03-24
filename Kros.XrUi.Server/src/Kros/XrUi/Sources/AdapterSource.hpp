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

#ifndef Kros_XrUi_Sources_AdapterSource_hpp
#define Kros_XrUi_Sources_AdapterSource_hpp

#include <functional>
#include <type_traits>

#include "Source.hpp"

namespace Kros::XrUi::Sources
{
	// TODO: Do not type erase inner source.
	//! \brief A Source that converts values between this Source's user and an another Source.
	template <typename T>
	class AdapterSource :
		public Source<T>
	{
		private:
			template <typename Func, typename Enable = void>
			struct FunctionValidityCheck
			{
				constexpr bool operator()(const Func &func)
				{
					return true;
				}
			};

			template <typename Func>
			struct FunctionValidityCheck<Func, typename std::enable_if<std::is_convertible<Func, bool>::value>::type>
			{
				bool operator()(const Func &func)
				{
					return func;
				}
			};

			// TODO: Why is the InnerSource typed erased?
			std::shared_ptr<void> mInnerSource;

			std::function<bool(void *t)> mCanGet;
			std::function<T(void *t)> mGet;
			std::function<std::optional<T>(void *t)> mTryGet;

			std::function<bool(void *t)> mCanSet;
			std::function<void(void *t, const T &v)> mSet;
			std::function<bool(void *t, const T &v)> mTrySet;

			boost::signals2::scoped_connection mInnerValueChangedConnection;
			typename Source<T>::ValueChangedEvent mValueChanged;

			template <typename U>
			inline void ConfigureGets(const std::shared_ptr<Source<U>> &inner, std::nullptr_t convertGet)
			{
				mCanGet = [](void *t) { return false; };
				mGet = nullptr;
				mTryGet = [](void *t) { return std::nullopt; };
			}

			template <typename U, typename Get>
			inline void ConfigureGets(const std::shared_ptr<Source<U>> &inner, Get &&convertGet)
			{
				if (FunctionValidityCheck<Get>()(convertGet))
				{
					mCanGet = [](void *t) { return static_cast<Source<U>*>(t)->CanGetValue(); };
					mGet = [convertGet](void *t) { return std::invoke(convertGet, static_cast<Source<U>*>(t)->GetValue()); };

					mTryGet =
						[convertGet](void *t)
						{
							auto opt = static_cast<Source<U>*>(t)->TryGetValue();
							return opt ? std::make_optional(std::invoke(convertGet, *opt)) : std::nullopt;
						};

					mInnerValueChangedConnection =
						inner->AddValueChangedHandler
						(
							[this, convertGet](const std::optional<U> &oldValue, const std::optional<U> &newValue)
							{
								if (oldValue)
								{
									std::optional<T> oldT = std::invoke(convertGet, *oldValue);

									if (newValue)
									{
										std::optional<T> newT = std::invoke(convertGet, *newValue);

										mValueChanged(oldT, newT);
									}
									else
										mValueChanged(oldT, std::nullopt);
								}
								else
								{
									if (newValue)
									{
										std::optional<T> newT = std::invoke(convertGet, *newValue);

										mValueChanged(std::nullopt, newT);
									}
									else
										mValueChanged(std::nullopt, std::nullopt);
								}
							}
						);
				}
				else
					ConfigureGets(inner, nullptr);
			}

			template <typename U>
			inline void ConfigureSets(const std::shared_ptr<Source<U>> &inner, std::nullptr_t convertSet)
			{
				mCanSet = [](void *t) { return false; };
				mSet = nullptr;
				mTrySet = [](void *t, const T &val) { return false; };
			}

			template <typename U, typename Set>
			inline void ConfigureSets(const std::shared_ptr<Source<U>> &inner, Set &&convertSet)
			{
				if (FunctionValidityCheck<Set>()(convertSet))
				{
					mCanSet = [](void *t) { return static_cast<Source<U>*>(t)->CanSetValue(); };
					mSet = [convertSet](void *t, const T &val) { static_cast<Source<U>*>(t)->SetValue(convertSet(val)); };
					mTrySet = [convertSet](void *t, const T &val) { return static_cast<Source<U>*>(t)->TrySetValue(convertSet(val)); };
				}
				else
					ConfigureSets(inner, nullptr);
			}
		public:
			// TODO: If Casting SFINAEs, use to_string.
			// TODO: Utils should have a cast that utilzied to_string if needed.
			template <typename S>
			AdapterSource(std::shared_ptr<S> inner) :
				AdapterSource(std::move(inner), [](auto &&u){ return T(u); }, [](auto &&t){ return U(t); })
			{
			}

			template <typename S, typename Get, typename Set>
			AdapterSource(std::shared_ptr<S> inner, Get &&convertGet, Set &&convertSet)
			{
				mInnerSource = inner;

				ConfigureGets(inner, std::forward<Get&&>(convertGet));
				ConfigureSets(inner, std::forward<Set&&>(convertSet));
			}

			template <typename S, typename Get>
			AdapterSource(std::shared_ptr<S> inner, Get &&convertGet) :
				AdapterSource(std::move(inner), std::forward<Get>(convertGet), nullptr)
			{
			}

			virtual ~AdapterSource() override = default;

			virtual bool CanGetValue() const override;
			virtual const T GetValue() const override;
			virtual const std::optional<T> TryGetValue() const override;
			virtual bool CanSetValue() const override;
			virtual void SetValue(const T &value) override;
			virtual bool TrySetValue(const T &value) override;
			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override;
	};

	template <typename T>
	inline bool AdapterSource<T>::CanGetValue() const
	{
		return mCanGet(mInnerSource.get());
	}

	template <typename T>
	inline const T AdapterSource<T>::GetValue() const
	{
		return mGet(mInnerSource.get());
	}

	template <typename T>
	inline const std::optional<T> AdapterSource<T>::TryGetValue() const
	{
		return mTryGet(mInnerSource.get());
	}

	template <typename T>
	inline bool AdapterSource<T>::CanSetValue() const
	{
		return mCanSet(mInnerSource.get());
	}

	template <typename T>
	inline void AdapterSource<T>::SetValue(const T &value)
	{
		mSet(mInnerSource.get(), value);
	}

	template <typename T>
	inline bool AdapterSource<T>::TrySetValue(const T &value)
	{
		return mTrySet(mInnerSource.get(), value);
	}

	template <typename T>
	inline boost::signals2::connection AdapterSource<T>::AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler)
	{
		return mValueChanged.connect(handler);
	}
}

#endif
