#ifndef __C_D3D9_EFFECT_GLOBAL_TWEAKABLES_H_INCLUDED__
#define __C_D3D9_EFFECT_GLOBAL_TWEAKABLES_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_


#include "irrString.h"
#include "CD3D9EffectAnnotationHelper.h"

namespace irr
{
namespace video  
{

	// value type
    //D3DXPT_VOID,
    //D3DXPT_BOOL,
    //D3DXPT_INT,
    //D3DXPT_FLOAT,
    //D3DXPT_STRING,
    //D3DXPT_TEXTURE,
    //D3DXPT_TEXTURE1D,
    //D3DXPT_TEXTURE2D,
    //D3DXPT_TEXTURE3D,
    //D3DXPT_TEXTURECUBE,
    //D3DXPT_SAMPLER,
    //D3DXPT_SAMPLER1D,
    //D3DXPT_SAMPLER2D,
    //D3DXPT_SAMPLER3D,
    //D3DXPT_SAMPLERCUBE,
    //D3DXPT_PIXELSHADER,
    //D3DXPT_VERTEXSHADER,
    //D3DXPT_PIXELFRAGMENT,
    //D3DXPT_VERTEXFRAGMENT,
    //D3DXPT_UNSUPPORTED,

	//class  type
    //D3DXPC_SCALAR,
    //D3DXPC_VECTOR,
    //D3DXPC_MATRIX_ROWS,
    //D3DXPC_MATRIX_COLUMNS,
    //D3DXPC_OBJECT,
    //D3DXPC_STRUCT,

struct SD3D9BaseGlobalTweakable
{
public:
	SD3D9BaseGlobalTweakable() noexcept
		: m_type(EEGTT_DUMMY)
		, m_name("")
		, m_objEnum(0)
		, m_object("")
		, m_space("")
		, m_effectSemanticType(EGTT_BEGIN)
		, m_spaceType(EELS_MATERIAL)
		, m_isLight(false)
		, m_lightType(video::E_LIGHT_TYPE::ELT_POINT)
		, m_textureName("")
	{}
	SD3D9BaseGlobalTweakable(E_EGTweakTypeGroup _type, const core::stringc &_name, video::E_GlobalTweakableSemanticTypes _semanticType)
		: m_type(_type)
		, m_name(_name)
		, m_objEnum(0)
		, m_object("")
		, m_space("")
		, m_effectSemanticType(_semanticType)
		, m_spaceType(EELS_MATERIAL)
		, m_isLight(false)
		, m_lightType(video::E_LIGHT_TYPE::ELT_COUNT)
		, m_textureName("")
	{}
	SD3D9BaseGlobalTweakable(const SD3D9BaseGlobalTweakable &_other) noexcept
	{
		m_type = _other.m_type;
		m_name = _other.m_name;
		m_objEnum = _other.m_objEnum;
		m_object = _other.m_object;
		m_space = _other.m_space;
		m_effectSemanticType = _other.m_effectSemanticType;
		m_spaceType = _other.m_spaceType;
		m_isLight = _other.m_isLight;
		m_lightType = _other.m_lightType;
		m_textureName = _other.m_textureName;
	}
	virtual ~SD3D9BaseGlobalTweakable()
	{}
	SD3D9BaseGlobalTweakable &operator=(const SD3D9BaseGlobalTweakable &_other)
	{
		if(this != &_other)
		{
			m_type = _other.m_type;
			m_name = _other.m_name;
			m_objEnum = _other.m_objEnum;
			m_object = _other.m_object;
			m_space = _other.m_space;
			m_effectSemanticType = _other.m_effectSemanticType;
			m_spaceType = _other.m_spaceType;
			m_isLight = _other.m_isLight;
			m_lightType = _other.m_lightType;
			m_textureName = _other.m_textureName;
		}
		return *this;
	}
	
	virtual const E_EGTweakTypeGroup getType() const
	{
		return m_type;
	}

	virtual const E_GlobalTweakableSemanticTypes& getSemanticType() const
	{
		return m_effectSemanticType;
	}

	virtual core::stringc getName() const
	{
		return m_name;
	}

	virtual void setObject(const core::stringc& _object) {};
	virtual void setSpace(const core::stringc& _space) {};
	virtual void setTextureName(const core::stringc& _textureName) {};
	virtual const bool isLight() const
	{
		return m_isLight;
	}
	virtual const video::E_LIGHT_TYPE& getLightType() const
	{
		return m_lightType;
	}
	virtual const E_EffectLightMaterialSpace& getSpaceType() const
	{
		return m_spaceType;
	}
	virtual const core::stringc getTextureName() const {
		return m_textureName;
	}

	core::stringc				m_name;
	E_EGTweakTypeGroup			m_type;
	core::stringc				m_object; //also known as frustum
	core::stringc				m_space;
	s32							m_objEnum;
	E_EffectLightMaterialSpace	m_spaceType;
	bool						m_isLight;
	video::E_LIGHT_TYPE			m_lightType;
	core::stringc				m_textureName;
	E_GlobalTweakableSemanticTypes m_effectSemanticType;
};

struct SD3D9TransformGlobalTweakable : public SD3D9BaseGlobalTweakable
{
public:
	SD3D9TransformGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object)
		: SD3D9BaseGlobalTweakable(EEGTT_TRANSFORM, _name, _type)
	{
		setObject(_object);
	}
	virtual ~SD3D9TransformGlobalTweakable()
	{}

	virtual void setObject(const core::stringc &_object)
	{
		m_object = _object;
		m_isLight = CD3D9EffectAnnotationHelper::determineLight(_object, m_lightType, m_objEnum);
	}
	virtual const bool isLight() const
	{
		return m_isLight;
	}
	virtual const video::E_LIGHT_TYPE& getLightType() const
	{
		return m_lightType;
	}
};

struct SD3D9LightCamGlobalTweakable : public SD3D9BaseGlobalTweakable
{
public:
	SD3D9LightCamGlobalTweakable(E_EGTweakTypeGroup _type, const core::stringc &_name, E_GlobalTweakableSemanticTypes _semType)
		: SD3D9BaseGlobalTweakable(_type, _name, _semType)
	{}
	virtual ~SD3D9LightCamGlobalTweakable()
	{}
	virtual void setObject(const core::stringc &_object)
	{
		m_object = _object;
		core::stringc enumType = "material";
		if(m_type == EEGTT_CAMERA)
		{
			enumType = "camera";
		}
		else if(m_type == EEGTT_LIGHT)
		{
			enumType = "light";
		}
		CD3D9EffectAnnotationHelper::determineEnumeration(_object, enumType, m_objEnum);
	}

	virtual void setSpace(const core::stringc &_space)
	{
		if(_space.equals_ignore_case("world"))
		{
			m_spaceType = EELS_WORLD;
		}
		else if(_space.equals_ignore_case("view"))
		{
			m_spaceType = EELS_VIEW;
		}
		else if(_space.equals_ignore_case("object"))
		{
			m_spaceType = EELS_OBJECT;
		}
		else
		{
			m_spaceType = EELS_MATERIAL;
		}
	}

	virtual const E_EffectLightMaterialSpace& getSpaceType() const
	{
		return m_spaceType;
	}
};

struct SD3D9LightGlobalTweakable : public SD3D9LightCamGlobalTweakable
{
public:
	SD3D9LightGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object, const core::stringc& _space)
		: SD3D9LightCamGlobalTweakable(EEGTT_LIGHT, _name, _type)
	{
		setObject(_object);
		setSpace(_space);
	}
	virtual ~SD3D9LightGlobalTweakable()
	{}

	virtual void setObject(const core::stringc &_object)
	{
		SD3D9LightCamGlobalTweakable::setObject(_object);
		CD3D9EffectAnnotationHelper::determineLight(_object, m_lightType, m_objEnum);
	}

	virtual const video::E_LIGHT_TYPE& getLightType() const
	{
		return m_lightType;
	}
};

struct SD3D9CameraGlobalTweakable : public SD3D9LightCamGlobalTweakable
{
public:
	SD3D9CameraGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object, const core::stringc& _space)
		: SD3D9LightCamGlobalTweakable(EEGTT_CAMERA, _name, _type)
	{
		setObject(_object);
		setSpace(_space);
	}
	virtual ~SD3D9CameraGlobalTweakable()
	{}
};

struct SD3D9MaterialGlobalTweakable : public SD3D9LightCamGlobalTweakable
{
public:
	SD3D9MaterialGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object, const core::stringc& _space)
		: SD3D9LightCamGlobalTweakable(EEGTT_MATERIAL, _name, _type)
	{
		setObject(_object);
		setSpace(_space);
	}
	virtual ~SD3D9MaterialGlobalTweakable()
	{}
};

struct SD3D9TextureGlobalTweakable : public SD3D9BaseGlobalTweakable
{
public:
	SD3D9TextureGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object, const core::stringc& _textureName)
		: SD3D9BaseGlobalTweakable(EEGTT_TEXTURE, _name, _type)
	{
		setObject(_object);
		setTextureName(_textureName);
	}
	virtual ~SD3D9TextureGlobalTweakable()
	{}
	virtual void setTextureName(const core::stringc& _textureName) {
		m_textureName = _textureName;
	}
	virtual const core::stringc getTextureName() const {
		return m_textureName;
	}
};

struct SD3D9OtherGlobalTweakable : public SD3D9BaseGlobalTweakable
{
public:
	SD3D9OtherGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object)
		: SD3D9BaseGlobalTweakable(EEGTT_OTHER, _name, _type)
	{
		setObject(_object);
	}
	virtual ~SD3D9OtherGlobalTweakable()
	{}
};

struct SD3D9ResetGlobalTweakable : public SD3D9BaseGlobalTweakable
{
public:
	SD3D9ResetGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object)
		: SD3D9BaseGlobalTweakable(EEGTT_RESET, _name, _type)
	{
		setObject(_object);
	}
	virtual ~SD3D9ResetGlobalTweakable()
	{}
};

struct SD3D9MouseGlobalTweakable : public SD3D9BaseGlobalTweakable
{
public:
	SD3D9MouseGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object)
		: SD3D9BaseGlobalTweakable(EEGTT_MOUSE, _name, _type)
	{
		setObject(_object);
	}
	virtual ~SD3D9MouseGlobalTweakable()
	{}
};

struct SD3D9TimingGlobalTweakable : public SD3D9BaseGlobalTweakable
{
public:
	SD3D9TimingGlobalTweakable(const core::stringc &_name, E_GlobalTweakableSemanticTypes _type, const core::stringc& _object)
		: SD3D9BaseGlobalTweakable(EEGTT_TIMING, _name, _type)
	{
		setObject(_object);
	}
	virtual ~SD3D9TimingGlobalTweakable()
	{}
};

} //end namespace video
} //end namespace irr
#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif //__C_D3D9_EFFECT_GLOBAL_TWEAKABLES_H_INCLUDED__