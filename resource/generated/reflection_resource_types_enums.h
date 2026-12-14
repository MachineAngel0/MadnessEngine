#include <stddef.h>
#include "runtime_registry.h"
#include "../resource/resource_types.h"

const char* Asset_Load_State_enum_string[] = {
	[ASSET_LOAD_STATE_UNLOADED]= "ASSET_LOAD_STATE_UNLOADED", 
	[ASSET_LOAD_STATE_LOADING]= "ASSET_LOAD_STATE_LOADING", 
	[ASSET_LOAD_STATE_UPLOADING]= "ASSET_LOAD_STATE_UPLOADING", 
	[ASSET_LOAD_STATE_READY]= "ASSET_LOAD_STATE_READY", 
	[ASSET_LOAD_STATE_FAILED]= "ASSET_LOAD_STATE_FAILED", 
	[ASSET_LOAD_STATE_MAX]= "ASSET_LOAD_STATE_MAX", 
};

const char* Asset_Type_enum_string[] = {
	[ASSET_TEXTURE]= "ASSET_TEXTURE", 
	[ASSET_FONT]= "ASSET_FONT", 
	[ASSET_SPRITE]= "ASSET_SPRITE", 
	[ASSET_STATIC_MESH]= "ASSET_STATIC_MESH", 
	[ASSET_SKINNED_MESH]= "ASSET_SKINNED_MESH", 
	[ASSET_AUDIO]= "ASSET_AUDIO", 
	[ASSET_SHADER]= "ASSET_SHADER", 
	[ASSET_MATERIAL]= "ASSET_MATERIAL", 
	[ASSET_SCENE]= "ASSET_SCENE", 
	[ASSET_PARTICLE_EFFECT]= "ASSET_PARTICLE_EFFECT", 
	[ASSET_PARTICLE_EMITTER]= "ASSET_PARTICLE_EMITTER", 
	[ASSET_TYPE_MAX]= "ASSET_TYPE_MAX", 
};

const char* Texture_Type_enum_string[] = {
	[TEXTURE_TYPE_TEXTURE]= "TEXTURE_TYPE_TEXTURE", 
	[TEXTURE_TYPE_FONT]= "TEXTURE_TYPE_FONT", 
};

const char* Texture_Format_enum_string[] = {
	[TEXTURE_FORMAT_DEFAULT]= "Texture_Format_Default",
};

const char* Texture_Filter_enum_string[] = {
	[TEXTURE_FILTER_NEAREST]= "Texture_Filter_Nearest",
	[TEXTURE_FILTER_LINEAR]= "Texture_Filter_Linear",
};

const char* Texture_Wrap_enum_string[] = {
	[Texture_Wrap_Repeat]= "Texture_Wrap_Repeat", 
	[Texture_Wrap_Mirror_Repeat]= "Texture_Wrap_Mirror_Repeat", 
	[Texture_Wrap_Clamp_Edge]= "Texture_Wrap_Clamp_Edge", 
	[Texture_Wrap_Clamp_Border]= "Texture_Wrap_Clamp_Border", 
	[Texture_Wrap_Mirror_Clamp_To_Edge]= "Texture_Wrap_Mirror_Clamp_To_Edge", 
};

const char* Shader_Renderpass_Type_enum_string[] = {
	"Renderpass_Type_Predepth", 
	"Renderpass_Type_Shadow", 
	"Renderpass_Type_Color", 
	"Renderpass_Type_Reserved1", 
	"Renderpass_Type_Reserved2", 
	"Renderpass_Type_Reserved3", 
	"Renderpass_Type_Reserved4", 
	"Renderpass_Type_Reserved5", 
};

const char* Shader_Blend_Mode_enum_string[] = {
	[Shader_Blend_Mode_Default]= "Shader_Blend_Mode_Default", 
	[Shader_Blend_Mode_Additive]= "Shader_Blend_Mode_Additive", 
	[Shader_Blend_Mode_Soft_Additive]= "Shader_Blend_Mode_Soft_Additive", 
	[Shader_Blend_Mode_Multiply]= "Shader_Blend_Mode_Multiply", 
	[Shader_Blend_Mode_Multiply2x]= "Shader_Blend_Mode_Multiply2x", 
	[Shader_Blend_Mode_Subtract]= "Shader_Blend_Mode_Subtract", 
	[Shader_Blend_Mode_Reverse_Subtract]= "Shader_Blend_Mode_Reverse_Subtract", 
	[Shader_Blend_Mode_Alpha]= "Shader_Blend_Mode_Alpha", 
	[Shader_Blend_Mode_PreMultiplied_Alpha]= "Shader_Blend_Mode_PreMultiplied_Alpha", 
};

const char* Mesh_PBR_Flags_enum_string[] = {
	"MESH_PIPELINE_COLOR", 
	"MESH_PIPELINE_NORMAL", 
	"MESH_PIPELINE_EMISSIVE", 
	"MESH_PIPELINE_ROUGHNESS", 
	"MESH_PIPELINE_METALLIC", 
	"MESH_PIPELINE_AO", 
	"MESH_PIPELINE_ENUM_MAX", 
};

const char* Light_Type_enum_string[] = {
	[LIGHT_TYPE_DIRECTIONAL]= "LIGHT_TYPE_DIRECTIONAL", 
	[LIGHT_TYPE_POINT]= "LIGHT_TYPE_POINT", 
	[LIGHT_TYPE_SPOT]= "LIGHT_TYPE_SPOT", 
	[LIGHT_TYPE_AREA]= "LIGHT_TYPE_AREA", 
};

const char* Camera_Movement_enum_string[] = {
	[CAMERA_MOVEMENT_FORWARD]= "CAMERA_MOVEMENT_FORWARD", 
	[CAMERA_MOVEMENT_BACKWARD]= "CAMERA_MOVEMENT_BACKWARD", 
	[CAMERA_MOVEMENT_LEFT]= "CAMERA_MOVEMENT_LEFT", 
	[CAMERA_MOVEMENT_RIGHT]= "CAMERA_MOVEMENT_RIGHT", 
};

const char* Camera_Type_enum_string[] = {
	[CAMERA_TYPE_FPS]= "CAMERA_TYPE_FPS",
	[CAMERA_TYPE_FREELOOK]= "CAMERA_TYPE_FREELOOK", 
	[CAMERA_TYPE_3D_PERSON]= "CAMERA_TYPE_3D_PERSON", 
	[CAMERA_TYPE_FIXED]= "CAMERA_TYPE_FIXED", 
	[CAMERA_TYPE_ETC]= "CAMERA_TYPE_ETC", 
};

const char* Index_Type_enum_string[] = {
	[INDEX_TYPE_U16]= "INDEX_TYPE_U16", 
	[INDEX_TYPE_U32]= "INDEX_TYPE_U32", 
};

const char* Battle_Spot_Type_enum_string[] = {
	[Battle_Spot_Type_PLAYER]= "Battle_Spot_Type_PLAYER", 
	[Battle_Spot_Type_ENEMY]= "Battle_Spot_Type_ENEMY", 
	[Battle_Spot_Type_DECISION_SPOT_PLAYER]= "Battle_Spot_Type_DECISION_SPOT_PLAYER", 
	[Battle_Spot_Type_DECISION_SPOT_ENEMY]= "Battle_Spot_Type_DECISION_SPOT_ENEMY", 
};

const char* Camera_Tag_enum_string[] = {
	[CAMERA_TAG_NOTHING]= "CAMERA_TAG_NOTHING",
	[CAMERA_TAG_DECISION_SPOT]= "CAMERA_TAG_DECISION_SPOT",
	[CAMERA_TAG_PLAYER_VIEW]= "CAMERA_TAG_PLAYER_VIEW",
	[CAMERA_TAG_ENEMY_VIEW]= "CAMERA_TAG_ENEMY_VIEW",
	[CAMERA_TAG_ENEMY_VIEW]= "CAMERA_TAG_ALL_VIEW",
};


void generate_runtime_enums_resources(Reflection_Registry* reflection_registry)
{
	const Reflection_Runtime_Enum Asset_Load_State_enum =
	{
		.name = "Asset_Load_State",
		.enum_names = Asset_Load_State_enum_string,
		.count = 6,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Asset_Load_State_enum);

	const Reflection_Runtime_Enum Asset_Type_enum =
	{
		.name = "Asset_Type",
		.enum_names = Asset_Type_enum_string,
		.count = 12,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Asset_Type_enum);

	const Reflection_Runtime_Enum Texture_Type_enum =
	{
		.name = "Texture_Type",
		.enum_names = Texture_Type_enum_string,
		.count = 2,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Texture_Type_enum);

	const Reflection_Runtime_Enum Texture_Format_enum =
	{
		.name = "Texture_Format",
		.enum_names = Texture_Format_enum_string,
		.count = 1,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Texture_Format_enum);

	const Reflection_Runtime_Enum Texture_Filter_enum =
	{
		.name = "Texture_Filter",
		.enum_names = Texture_Filter_enum_string,
		.count = 2,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Texture_Filter_enum);

	const Reflection_Runtime_Enum Texture_Wrap_enum =
	{
		.name = "Texture_Wrap",
		.enum_names = Texture_Wrap_enum_string,
		.count = 5,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Texture_Wrap_enum);

	const Reflection_Runtime_Enum Shader_Renderpass_Type_enum =
	{
		.name = "Shader_Renderpass_Type",
		.enum_names = Shader_Renderpass_Type_enum_string,
		.count = 8,
		.type = Reflection_Enum_Type_Bitflag,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Shader_Renderpass_Type_enum);

	const Reflection_Runtime_Enum Shader_Blend_Mode_enum =
	{
		.name = "Shader_Blend_Mode",
		.enum_names = Shader_Blend_Mode_enum_string,
		.count = 9,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Shader_Blend_Mode_enum);

	const Reflection_Runtime_Enum Mesh_PBR_Flags_enum =
	{
		.name = "Mesh_PBR_Flags",
		.enum_names = Mesh_PBR_Flags_enum_string,
		.count = 7,
		.type = Reflection_Enum_Type_Bitflag,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Mesh_PBR_Flags_enum);

	const Reflection_Runtime_Enum Light_Type_enum =
	{
		.name = "Light_Type",
		.enum_names = Light_Type_enum_string,
		.count = 4,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Light_Type_enum);

	const Reflection_Runtime_Enum Camera_Movement_enum =
	{
		.name = "Camera_Movement",
		.enum_names = Camera_Movement_enum_string,
		.count = 4,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Camera_Movement_enum);

	const Reflection_Runtime_Enum Camera_Type_enum =
	{
		.name = "Camera_Type",
		.enum_names = Camera_Type_enum_string,
		.count = 7,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Camera_Type_enum);

	const Reflection_Runtime_Enum Index_Type_enum =
	{
		.name = "Index_Type",
		.enum_names = Index_Type_enum_string,
		.count = 2,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Index_Type_enum);

	const Reflection_Runtime_Enum Battle_Spot_Type_enum =
	{
		.name = "Battle_Spot_Type",
		.enum_names = Battle_Spot_Type_enum_string,
		.count = 4,
		.type = Reflection_Enum_Type_Normal,
		.bitflag_values = NULL, //filled in the function if applicable
	};
	reflection_registry_add_enums(reflection_registry, Battle_Spot_Type_enum);

}
