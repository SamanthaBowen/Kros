#ifndef Unicorn_Xr_Viewers_Viewer_hpp
#define Unicorn_Xr_Viewers_Viewer_hpp

#include <unordered_map>

#include "Entity.hpp"
#include "View.hpp"

namespace Unicorn::Xr
{
	class Layer;

	namespace Layers
	{
		class UiLayer;
	}

	namespace Widgets
	{
		class TextCaret;

		namespace Features
		{
			class TextFeatureBase;

			template <typename Text>
			class TextFeature;
		}
	}

	class Viewer :
		public Entity
	{
		friend Layers::UiLayer;

		template <typename Text>
		friend class Widgets::Features::TextFeature;

		public:
			Viewer();
			Viewer(const Utils::Text::utf8 &name);

			virtual ~Viewer();

			const std::vector<const View *> &GetViews() const;

			template <typename Handler>
			boost::signals2::connection AddViewAddedHandler(Handler &&handler);

			virtual void Update() = 0;
			void LookAt(const boost::qvm::vec<Geometry::Length, 3> &absoluteTarget);
		protected:
			View *AddView(std::optional<Aux::Media::Video::StereoChannel> channel, Geometry::Space space, detail::RenderSurface surface);
			void Render();

			virtual std::shared_ptr<Widgets::TextCaret> ConsiderCaret
			(
				Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<Pose::Length, 3> &relativePosition
			) = 0;
		private:
			struct ViewInfo;

			std::vector<std::shared_ptr<Layer>> mLayers;
			std::vector<const View *> mViews;
			std::unordered_map<const View *, ViewInfo> mViewInfos;
			std::map<Aux::Media::Video::StereoChannel, size_t> mViewIndexesByChannel;
			Ogre::SceneNode *mCameraNode;

			boost::signals2::signal<void (const View *)> mViewAdded;

			void AddLayer(std::shared_ptr<Layer> layer);
	};

	template <typename Handler>
	boost::signals2::connection Viewer::AddViewAddedHandler(Handler &&handler)
	{
		return mViewAdded.connect(std::forward<Handler>(handler));
	}
}

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

#endif
