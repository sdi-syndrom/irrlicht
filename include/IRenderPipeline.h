#ifndef __I_RENDER_PIPELINE_H_INCLUDED__
#define __I_RENDER_PIPELINE_H_INCLUDED__

#include "IVideoDriver.h"
#include "ESceneNodeRenderPassTypes.h"

namespace irr
{
	namespace scene
	{
		class ICameraSceneNode;
		class ISceneNode;

		class IRenderPipeline
		{
		public:
			virtual ~IRenderPipeline() {}
			virtual void processPipelineScene() = 0;
			virtual void drawOffScreenQuad() = 0;
			virtual void drawCurrentObject() = 0;
			virtual scene::ICameraSceneNode* getActiveCamera() const = 0;
			virtual core::array<ISceneNode*> getLightList() const = 0;
		};

	} // end namespace scene
} // end namespace irr

#endif // __I_RENDER_PIPELINE_H_INCLUDED__
