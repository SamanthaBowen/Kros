#ifndef Unicorn_Xr_Widgets_Features_Feature_hpp
#define Unicorn_Xr_Widgets_Features_Feature_hpp

#include <memory>
#include <string>

#include <boost/signals2/signal.hpp>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Aux/Commands/UndoRedoHistory.hpp>

#include "Unicorn/Xr/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"

#include "FeatureBase.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	/*!
		\brief A base class of Widgets that are bound to data or a function via a Source.

		A base class of Widgets that are bound to data or a function via a Source.
		This allows quick development of UI applications.

		\tparam T The type of object to bind to.
	*/
	template <typename T>
	class Feature :
		public FeatureBase
	{
		private:
			Sources::WrapperSource<T> mWrapperSource;
			boost::signals2::scoped_connection mSourceChangedConnection;
			boost::signals2::scoped_connection mValueChangedConnection;
		public:
			Feature(const Utils::Text::utf8 &name) :
				Feature(name, std::make_shared<Sources::StorageSource<T>>())
			{
			}

			Feature(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<T>> &source) :
				FeatureBase(name),
				mWrapperSource(source)
			{
				mSourceChangedConnection =
					mWrapperSource.AddInnerSourceChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							// Invalidate the Undo&Redo History.
							if (mUndoRedoHistory)
								mUndoRedoHistory->Clear();
						}
					);

				mValueChangedConnection =
					mWrapperSource.AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							HandleValueChanged(o, n);
						}
					);
			}

			template <typename S>
			Feature(const Utils::Text::utf8 &name, const std::shared_ptr<S> &source) :
				FeatureBase(name),
				mWrapperSource(source)
			{
				mSourceChangedConnection =
					mWrapperSource.AddInnerSourceChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							// Invalidate the Undo&Redo History.
							if (mUndoRedoHistory)
								mUndoRedoHistory->Clear();
						}
					);

				mValueChangedConnection =
					mWrapperSource.AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							HandleValueChanged(o, n);
						}
					);
			}

			Feature(const Utils::Text::utf8 &name, const T &value) :
				Feature(name, std::make_shared<Sources::StorageSource<T>>(value))
			{
			}

			virtual ~Feature() = default;

			/*!
				\return The Source that represents an object location to read or write.
			*/
			std::shared_ptr<Sources::Source<T>> GetSource() const
			{
				return mWrapperSource.GetInnerSource();
			}

			/*!
				\brief Set the Source that represents an object location to read or write.
			*/
			void SetSource(std::shared_ptr<Sources::Source<T>> source)
			{
				mWrapperSource.SetInnerSource(source);
			}

			template <typename Func>
			boost::signals2::connection AddSourceChangedHandler(Func &&func) { return mWrapperSource.AddInnerSourceChangedHandler(func); }
			template <typename Func>
			void RemoveSourceChangedHandler(Func &&func) { mWrapperSource.RemoveInnerSourceChangedHandler(func); }

			bool CanGetValue() const;

			/*!
				\return The current value of the binded Source.
			*/
			const T GetValue() const;

			/*!
				\brief Try to get the current value of the binded Source.

				\return If able to read, the current value of the binded Source. Otherwise, an empty optional.
			*/
			const std::optional<T> TryGetValue() const;

			bool CanSetValue() const;

			/*!
				\brief Set the current value of the binded Source.
			*/
			void SetValue(const T &value);

			template <typename Func>
			boost::signals2::connection AddValueChangedHandler(Func &&func) { return mWrapperSource.AddValueChangedHandler(func); }
			template <typename Func>
			void RemoveValueChangedHandler(Func &&func) { mWrapperSource.RemoveValueChangedHandler(func); }
		protected:
			Sources::WrapperSource<T> *GetWrapperSource()
			{
				return &mWrapperSource;
			}

			const Sources::WrapperSource<T> *GetWrapperSource() const
			{
				return &mWrapperSource;
			}

			virtual void HandleValueChanged(const std::optional<T> &oldValue, const std::optional<T> &newValue)
			{
			}
	};

	template <typename T>
	bool Feature<T>::CanGetValue() const
	{
		return mWrapperSource.CanGetValue();
	}

	template <typename T>
	const T Feature<T>::GetValue() const
	{
		return mWrapperSource.GetValue();
	}

	template <typename T>
	const std::optional<T> Feature<T>::TryGetValue() const
	{
		return mWrapperSource.TryGetValue();
	}

	template <typename T>
	bool Feature<T>::CanSetValue() const
	{
		return mWrapperSource.CanSetValue();
	}

	template <typename T>
	void Feature<T>::SetValue(const T &value)
	{
		// TODO: Push SetValue Delta to Undo&Redo History.

		mWrapperSource.SetValue(value);
	}
}
}
}
}

#endif
