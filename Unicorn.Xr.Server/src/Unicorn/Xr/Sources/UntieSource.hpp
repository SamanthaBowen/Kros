#ifndef Unicorn_Xr_Sources_UntieSource_hpp
#define Unicorn_Xr_Sources_UntieSource_hpp

#include <functional>

#include "Source.hpp"

namespace Unicorn::Xr::Sources
{
	template <typename T, size_t Index>
	class UntieSource;

	/*!
		\return A Source which adapts the std::pair value from a source into a value from an element.
	*/
	template <typename T0, typename T1, size_t Index>
	class UntieSource<std::pair<T0, T1>, Index> :
		public Source<std::tuple_element_t<Index, std::pair<T0, T1>>>
	{
		private:
			using Element = std::tuple_element_t<Index, std::pair<T0, T1>>;

			std::shared_ptr<Source<std::pair<T0, T1>>> mInnerSource;

			static constexpr std::optional<Element> Get(const std::optional<std::pair<T0, T1>> &tied)
			{
				if (tied)
					return std::get<Index>(*tied);
				else
					return std::nullopt;
			}
		public:
			template <typename S>
			UntieSource(std::shared_ptr<S> innerSource) :
				mInnerSource(std::move(innerSource))
			{
			}

			virtual ~UntieSource() override = default;

			virtual bool CanGetValue() const override
			{
				return mInnerSource->CanGetValue();
			}

			virtual const Element GetValue() const override
			{
				return std::get<Index>(mInnerSource->GetValue());
			}

			virtual const std::optional<Element> TryGetValue() const override
			{
				return Get(mInnerSource->TryGetValue());
			}

			virtual bool CanSetValue() const override
			{
				return mInnerSource->CanSetValue();
			}

			virtual void SetValue(const Element &value) override
			{
				auto inner = mInnerSource->GetValue();

				std::get<Index>(inner) = value;

				mInnerSource->SetValue(inner);
			}

			virtual bool TrySetValue(const Element &value) override
			{
				auto inner = mInnerSource->TryGetValue();

				if (inner)
				{
					std::get<Index>(*inner) = value;
					return mInnerSource->TrySetValue(*inner);
				}
				else
					return false;
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<Element>::ValueChangedHandler &handler) override
			{
				return
					mInnerSource->AddValueChangedHandler
					(
						[handler](auto &&o, auto &&n)
						{
							handler(Get(o), Get(n));
						}
					);
			}
	};
}

#endif
