// In main.cpp (28.Effects)

#include <irrlicht.h>
#include "SColor.h"
#include <iostream>
#include "driverChoice.h"

using namespace irr;

#ifdef _MSC_VER
#pragma comment(lib, "Irrlicht.lib")
#endif


using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;


class MyEffectCallBack : public video::IEffectSetCallBack {
public:
    virtual void OnSetValues(video::IEffectMaterialRendererServices* services, s32 userData) {
        irr::f32 lightRadius = 400.0f; // MUSS mit light->getLightData().Radius übereinstimmen!
        const bool success = services->setEffectValue("LightRadius", &lightRadius, 1);
        if (!success) {
            printf("=== FAILED to set LightRadius! ===\n");
        } else {
            printf("=== LightRadius set to %.1f ===\n", lightRadius);
        }
    }
};

int main()
{
    IrrlichtDevice* device = createDevice(EDT_DIRECT3D9, dimension2d<u32>(1280, 720), 32, false, true, false);
    IVideoDriver* driver = device->getVideoDriver();
    ISceneManager* smgr = device->getSceneManager();
    MyEffectCallBack* mec = new MyEffectCallBack();
    
    // ===== PUNKT-LICHT ERSTELLEN =====
    ILightSceneNode* light = smgr->addLightSceneNode(0, vector3df(0, 100, 0), SColorf(1.0f, 1.0f, 1.0f), 250.0f);
    light->setLightType(ELT_POINT);
    light->getLightData().Radius = 400.0f;  // Optimal fuer Schatten-Groesse!
    
    //scene::ISceneNodeAnimator* anim = smgr->createFlyCircleAnimator(core::vector3df(0, 100.3f, 0), 200.0f);
    //light->addAnimator(anim);
    //anim->drop();

    // Licht-Visualisierung (kleine Kugel)
    //ISceneNode* lightBall = smgr->addSphereSceneNode(5.0f, 16, light);
    //lightBall->setMaterialFlag(EMF_LIGHTING, false);
    //lightBall->setMaterialType(EMT_SOLID);
    
    // ===== TEST-GEOMETRIE =====
    // Boden
    ISceneNode* ground = smgr->addMeshSceneNode(smgr->addHillPlaneMesh("myHillPlane", core::dimension2d<f32>(400, 400), core::dimension2d<u32>(100, 100)));

    ground->setMaterialTexture(0, driver->getTexture("../../media/wall.bmp"));
    ground->setMaterialFlag(video::EMF_LIGHTING, true);
    ground->setPosition(core::vector3df(0, -100, 0));

    //ISceneNode* ground = smgr->addCubeSceneNode(1.0f);
    //ground->setScale(vector3df(400, 1, 400));
    //ground->setPosition(vector3df(0, -50, 0));
    //ground->setMaterialTexture(0, driver->getTexture("../../media/wall.bmp"));
    //ground->setMaterialFlag(EMF_LIGHTING, true);
    
    // Würfel 1
    ISceneNode* cube1 = smgr->addCubeSceneNode(30.0f);
    cube1->setPosition(vector3df(0, 0, 0));
    cube1->setMaterialTexture(0, driver->getTexture("../../media/wall.bmp"));
    cube1->setMaterialFlag(EMF_LIGHTING, true);
    
    //// Würfel 2
    //ISceneNode* cube2 = smgr->addCubeSceneNode(30.0f);
    //cube2->setPosition(vector3df(70, 0, 0));
    //cube2->setMaterialTexture(0, driver->getTexture("../../media/t351sml.jpg"));
    //cube2->setMaterialFlag(EMF_LIGHTING, true);
    
    video::IGPUProgrammingServices* gpu = driver->getGPUProgrammingServices();
    // ===== CUBE-MAP SHADOW EFFEKT LADEN =====
    s32 shadowEffect = gpu->addSceneEffectMaterialFromFile("../../media/shadowPoint.fx", mec, 112);
    
    if (shadowEffect == -1)
    {
        printf("ERROR: Could not load shadowPoint.fx\n");
        device->drop();
        return 1;
    }
    
    printf("Shadow Effect loaded: %d\n", shadowEffect);
    
    // ===== KAMERA =====
    ICameraSceneNode* camera = smgr->addCameraSceneNodeFPS(0, 100.0f, 0.5f);
    camera->setPosition(vector3df(0, 50, -200));
    camera->setTarget(vector3df(0, 0, 0));
    
    //device->getCursorControl()->setVisible(false);
    
    // ===== RENDER-LOOP =====
    int lastFPS = -1;
    while (device->run())
    {
        // Licht bewegen (Kreis)
        /*u32 time = device->getTimer()->getTime();
        f32 angle = (time / 1000.0f) * 0.5f;
        light->setPosition(vector3df(
            cosf(angle) * 150.0f,
            100.0f,
            sinf(angle) * 150.0f
        ));*/
        
        driver->beginScene(true, true, SColor(255, 100, 100, 140));
        smgr->drawAll();
        driver->endScene();
        
        int fps = driver->getFPS();
        if (lastFPS != fps)
        {
            stringw str = L"Point Light Shadow Test [FPS: ";
            str += fps;
            str += L"]";
            device->setWindowCaption(str.c_str());
            lastFPS = fps;
        }
    }
    
    device->drop();
    return 0;
}