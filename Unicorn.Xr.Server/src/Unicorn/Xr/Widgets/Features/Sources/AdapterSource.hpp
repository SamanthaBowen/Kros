#ifndef Unicorn_Xr_Widgets_Features_Sources_AdapterSource_hpp
#define Unicorn_Xr_Widgets_Features_Sources_AdapterSource_hpp

#include <functional>
#include <type_traits>

#include "../Source.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
namespace Sources
{
	/*!
		\return A Source that converts values between this Source's user and an another Source.
	*/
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
			std::function<boost::optional<T>(void *t)> mTryGet;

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
				mTryGet = [](void *t) { return boost::none; };
			}

			template <typename U, typename Get>
			inline void ConfigureGets(const std::shared_ptr<Source<U>> &inner, Get &&convertGet)
			{
				if (FunctionValidityCheck<Get>()(convertGet))
				{
					mCanGet = [](void *t) { return static_cast<Source<U>*>(t)->CanGetValue(); };
					mGet = [convertGet](void *t) { return convertGet(static_cast<Source<U>*>(t)->GetValue()); };

					mTryGet =
						[convertGet](void *t)
						{
							auto opt = static_cast<Source<U>*>(t)->TryGetValue();
							return opt ? boost::make_optional(convertGet(*opt)) : boost::none;
						};

					mInnerValueChangedConnection =
						inner->AddValueChangedHandler
						(
							[this, convertGet](boost::optional<const U &> oldValue, boost::optional<const U &> newValue)
							{
								if (oldValue)
								{
									const T &oldT = convertGet(*oldValue);

									if (newValue)
									{
										const T &newT = convertGet(*newValue);

										mValueChanged
										(
											boost::optional<const T &>(oldT), boost::optional<const T &>(newT)
										);
									}
									else
									{
										mValueChanged
										(
											boost::optional<const T &>(oldT), boost::none
										);
									}
								}
								else
								{
									if (newValue)
									{
										const T &newT = convertGet(*newValue);

										mValueChanged
										(
											boost::none, boost::optional<const T &>(newT)
										);
									}
									else
									{
										mValueChanged
										(
											boost::none, boost::none
										);
									}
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
			template <typename U>
			AdapterSource(std::shared_ptr<Source<U>> inner) :
				AdapterSource(inner, [](auto &&u){ return T(u); }, [](auto &&t){ return U(t); })
			{
			}

			template <typename U, typename Get, typename Set>
			AdapterSource(std::shared_ptr<Source<U>> inner, Get &&convertGet, Set &&convertSet)
			{
				mInnerSource = inner;

				ConfigureGets(inner, std::forward<Get&&>(convertGet));
				ConfigureSets(inner, std::forward<Set&&>(convertSet));
			}

			virtual ~AdapterSource() override = default;

			virtual bool CanGetValue() const override
			{
				return mCanGet(mInnerSource.get());
			}

			virtual const T GetValue() const override
			{
				return mGet(mInnerSource.get());
			}

			virtual const boost::optional<T> TryGetValue() const override
			{
				return mTryGet(mInnerSource.get());
			}

			virtual bool CanSetValue() const override
			{
				return mCanSet(mInnerSource.get());
			}

			virtual void SetValue(const T &value) override
			{
				mSet(mInnerSource.get(), value);
			}

			virtual bool TrySetValue(const T &value) override
			{
				return mTrySet(mInnerSource.get(), value);
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mValueChanged.connect(handler);
			}
	};
}
}
}
}
}

#endif
