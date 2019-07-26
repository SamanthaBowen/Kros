#ifndef Unicorn_Aux_Input_Controller_hpp
#define Unicorn_Aux_Input_Controller_hpp

#include <any>
#include <unordered_map>

#include "Path.hpp"
#include "StorageState.hpp"

namespace Unicorn::Aux::Input
{
	class Controller
	{
		public:
			const std::any &Access(const Path<void> &path) const;

			template <typename T>
			const T &Access(const Path<T> &path) const;
		protected:
			class ControllerBuilder
			{
				friend Controller;

				public:
					template <typename T>
					ControllerBuilder &AddField(const Path<void> &path, T field) &;
					template <typename T>
					ControllerBuilder &&AddField(const Path<void> &path, T field) &&;

					template <typename T>
					ControllerBuilder &AddField(const Path<T> &path, T field) &;
					template <typename T>
					ControllerBuilder &&AddField(const Path<T> &path, T field) &&;

					template <typename T>
					ControllerBuilder &AddField(const StatePath<const T> &path) &;
					template <typename T>
					ControllerBuilder &&AddField(const StatePath<const T> &path) &&;
				private:
					std::unordered_map<Path<void>, std::any> mFields;
					
					template <typename T>
					ControllerBuilder &AddFieldChecked(const Path<T> &path, T field) &;
					template <typename T>
					ControllerBuilder &&AddFieldChecked(const Path<T> &path, T field) &&;
			};

			Controller(ControllerBuilder &&builder);

			/*
			std::any &Access(const Path<void> &path);

			template <typename T>
			T &Access(const Path<T> &path);
			*/
		private:
			std::unordered_map<Path<void>, std::any> mFields;
	};

	template <typename T>
	inline const T &Controller::Access(const Path<T> &path) const
	{
		return std::any_cast<const T &>(Access(Path<void>(path)));
	}

	/*
	template <typename T>
	inline T &Controller::Access(const Path<T> &path)
	{
		return std::any_cast<T &>(Access(Path<void>(path)));
	}
	*/

	template <typename T>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddField(const Path<void> &path, T field) &
	{
		mFields.emplace(path, field);
		return *this;
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField(const Path<void> &path, T field) &&
	{
		mFields.emplace(path, field);
		return std::move(*this);
	}

	template <typename T>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddField(const Path<T> &path, T field) &
	{
		return AddFieldChecked(path, field);
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField(const Path<T> &path, T field) &&
	{
		return std::move(*this).AddFieldChecked(path, field);
	}

	template <typename T>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddField(const StatePath<const T> &path) &
	{
		return
			AddFieldChecked(path, std::static_pointer_cast<State<const T>>(std::make_shared<StorageState<T>>()));
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddField(const StatePath<const T> &path) &&
	{
		return
			std::move(*this).AddFieldChecked(path, std::static_pointer_cast<State<const T>>(std::make_shared<StorageState<T>>()));
	}
	
	template <typename T>
	inline Controller::ControllerBuilder &Controller::ControllerBuilder::AddFieldChecked(const Path<T> &path, T field) &
	{
		mFields.emplace(path, field);
		return *this;
	}

	template <typename T>
	inline Controller::ControllerBuilder &&Controller::ControllerBuilder::AddFieldChecked(const Path<T> &path, T field) &&
	{
		mFields.emplace(path, field);
		return std::move(*this);
	}
}

#endif
