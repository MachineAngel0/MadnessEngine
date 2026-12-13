#include "animation_system.h"

Animation_System* animation_init(Memory_System* memory_system)
{
    Animation_System* animation_system = memory_system_alloc(memory_system, sizeof(Animation_System),
                                                             MEMORY_SUBSYSTEM_ANIMATION);

    //frame allocator

    //NOTE: should be more than skinned mesh count in theory
    u64 animation_gpu_matrix_byte_size = MAX_SKINNED_MESH_COUNT * sizeof(mat4s) * 64/*average joint count but could be more*/;
    animation_system->frame_allocator = memory_system_allocator_create(memory_system, animation_gpu_matrix_byte_size,
                                                                       MEMORY_SUBSYSTEM_ANIMATION, "animation");

    return animation_system;
}

bool animation_deinit(Animation_System* animation_system, Memory_System* memory_system)
{
    return false;
}

Madness_Animation_Instance* animation_system_get_animation_data(Animation_System* animation_system,
                                                       const Animation_Handle animation_handle)
{
    return &animation_system->animation_instance[animation_handle.handle];
}

Madness_Animation* animation_system_get_source_animation_data(Animation_System* animation_system,
                                                       u32 skinned_mesh_index)
{
    return &animation_system->animation_data[skinned_mesh_index];
}


void animation_acquire_new(Asset_System* asset_system, Madness_Skinned_Mesh* madness_mesh, u32 skinned_mesh_idx)
{
    Animation_System* animation_system = asset_system->animation_system;

    Madness_Animation* animation_data = &animation_system->animation_data[skinned_mesh_idx];
    animation_system->animation_count++;
    animation_data->animation_data = madness_mesh->animation_data;
}

void animation_acquire_instance(Asset_System* asset_system, u32 skinned_mesh_idx,
                                Animation_Handle* out_handle, u32* out_skinned_idx)
{
    Animation_System* animation_system = asset_system->animation_system;

    Madness_Animation* animation_data = &animation_system->animation_data[skinned_mesh_idx];

    //TODO: free list
    Madness_Animation_Instance* animation_instance = &animation_system->animation_instance[animation_system->animation_instance_count];
    animation_instance->joint_count = animation_data->animation_data->joint_count;
    animation_instance->animation_idx = skinned_mesh_idx;

    out_handle->handle = animation_system->animation_instance_count;
    out_handle->gen = 0;
    animation_system->animation_instance_count++;


    animation_instance->local_translation = allocator_heap_alloc(
        asset_system->heap_allocator, sizeof(vec3s) * animation_instance->joint_count);
    animation_instance->local_rotation =
        allocator_heap_alloc(asset_system->heap_allocator, sizeof(versors) * animation_instance->joint_count);
    animation_instance->local_scale = allocator_heap_alloc(
        asset_system->heap_allocator, sizeof(vec3s) * animation_instance->joint_count);
    animation_instance->gpu_matrix = allocator_heap_alloc(
        asset_system->heap_allocator, sizeof(mat4s) * animation_instance->joint_count);

    animation_instance->skinned_matrix_offset = animation_system->skinned_matrix_offset_count2;
    *out_skinned_idx = animation_system->skinned_matrix_offset_count2;
    animation_system->skinned_matrix_offset_count2 += animation_data->animation_data->joint_count;


    for (u32 j = 0; j < animation_instance->joint_count; j++)
    {
        vec4s translation = {0};
        mat4s rotation = {0};
        vec3s scale = {0};

        glms_decompose(
            animation_data->animation_data->resting_pose_local_matrix[j],
            &translation,
            &rotation,
            &scale
        );

        glm_vec3_copy(translation.raw, animation_instance->local_translation[j].raw);
        // glm_quat_copy(rotation, sk_mesh_inst->local_rotation[j].raw);
        animation_instance->local_rotation[j] = glms_mat4_quat(rotation);
        glm_vec3_copy(scale.raw, animation_instance->local_scale[j].raw);
    }


    animation_instance->current_animation_index = 0;
    animation_instance->current_time = 0;
    animation_instance->looping = true;
}



void animation_system_update(Animation_System* animation_system, float delta_time)
{
     PROFILE_ZONE(animation_system_update)

    //update and interpolate the local transformations for the playing animations
    //create the local matrix
    // joint1 =  local parent * local joint
    // joint2 =  joint1 * inverse_bind_matrix
    //send to the gpu for the shader to work

    allocator_clear(animation_system->frame_allocator);


    //TODO: we can multithread the animation updates, but the upload into the array has to be ordered
    // or we use the count and offset, which we will know somehow, to upload into that part of the array
    /*Job_Counter* job_counter = job_counter_create("animation update", 100);
    job_create_with_counter();*/

    u32 joint_count = 0;
    for (u32 anim_idx = 0; anim_idx < animation_system->animation_instance_count; ++anim_idx)
    {
        joint_count += animation_system->animation_instance[anim_idx].joint_count;
    }

    animation_system->skinned_matrix_array = array_create(mat4s, joint_count, animation_system->frame_allocator);

    //can be jobified
    for (u32 anim_idx = 0; anim_idx < animation_system->animation_instance_count; ++anim_idx)
    {
        Madness_Animation_Instance* anim_inst = &animation_system->animation_instance[anim_idx];
        Madness_Animation* madness_anim = &animation_system->animation_data[anim_inst->animation_idx ];

        GLTF_Animation_Data* animation_data = madness_anim->animation_data;
        Animation* anim_data = &animation_data->animations[anim_inst->current_animation_index];

        /*for (u32 j = 0; j < animation_data->joint_count; j++)
        {
            vec4s translation = {0};
            mat4s rotation= {0};
            vec3s scale= {0};

            glms_decompose(
                animation_data->resting_pose_local_matrix[j],
                &translation,
                &rotation,
                &scale
            );



            glm_vec3_copy(translation.raw, madness_anim->local_translation[j].raw);
            // glm_quat_copy(rotation, sk_mesh_inst->local_rotation[j].raw);
            madness_anim->local_rotation[j] = glms_mat4_quat(rotation);
            glm_vec3_copy(scale.raw, madness_anim->local_scale[j].raw);
        }*/


        anim_inst->current_time += delta_time;

        if (anim_inst->current_time >= anim_data->anim_end)
        {
            //TODO: at some point this should be its own array of inactive animations
            if (anim_inst->looping)
            {
                while (anim_inst->current_time >= anim_data->anim_end)
                {
                    anim_inst->current_time -= (anim_data->anim_end - anim_data->anim_start);
                }
            }
        }


        for (u32 channel_idx = 0; channel_idx < anim_data->channel_count; channel_idx++)
        {
            const Animation_Channel* channel = &anim_data->channels[channel_idx];
            const Animation_Sampler* sampler = &anim_data->samplers[channel->sampler_idx];

            u32 j_idx = channel->joint_index;

            for (size_t timestamp_idx = 0; timestamp_idx < sampler->timestamps_count - 1; timestamp_idx++)
            {
                if (sampler->interpolation_type != Animation_Interpolation_Type_Linear)
                {
                    // DEBUG("ANIMATION UPDATE: Only using linear interpolations, which this is not");
                    continue;
                }

                // Get the input keyframe values for the current time stamp
                if ((anim_inst->current_time >= sampler->timestamps[timestamp_idx]) && (
                    anim_inst->current_time <= sampler->timestamps[timestamp_idx + 1]))
                {
                    float interp_val = (anim_inst->current_time - sampler->timestamps[timestamp_idx]) / (sampler->
                        timestamps[timestamp_idx + 1] - sampler->timestamps[timestamp_idx]);
                    switch (channel->animation_path_type)
                    {
                    case Animation_Path_Type_Invalid:
                        MASSERT(false);
                        break;
                    case Animation_Path_Type_Translation:
                        anim_inst->local_translation[j_idx] = glms_vec3_lerp(
                            sampler->interperlation_data.trs_vec3[timestamp_idx],
                            sampler->interperlation_data.trs_vec3[timestamp_idx +
                                1], interp_val);
                        break;
                    case Animation_Path_Type_Rotation:
                        versors q1;
                        q1.x = sampler->interperlation_data.trs_vec4[timestamp_idx].x;
                        q1.y = sampler->interperlation_data.trs_vec4[timestamp_idx].y;
                        q1.z = sampler->interperlation_data.trs_vec4[timestamp_idx].z;
                        q1.w = sampler->interperlation_data.trs_vec4[timestamp_idx].w;

                        versors q2;
                        q2.x = sampler->interperlation_data.trs_vec4[timestamp_idx + 1].x;
                        q2.y = sampler->interperlation_data.trs_vec4[timestamp_idx + 1].y;
                        q2.z = sampler->interperlation_data.trs_vec4[timestamp_idx + 1].z;
                        q2.w = sampler->interperlation_data.trs_vec4[timestamp_idx + 1].w;

                        anim_inst->local_rotation[j_idx] = glms_quat_normalize(
                            glms_quat_slerp(q1, q2, interp_val));

                        break;
                    case Animation_Path_Type_Scale:
                        anim_inst->local_scale[j_idx] = glms_vec3_lerp(
                            sampler->interperlation_data.trs_vec3[timestamp_idx],
                            sampler->interperlation_data.trs_vec3[timestamp_idx + 1],
                            interp_val);
                        break;
                    case Animation_Path_Type_Weights:
                        M_ERROR("Animation_Path_Type_Weights: unhandled type");
                        break;
                    case Animation_Path_Type_Max:
                        MASSERT(false);
                        break;
                    }
                }
            }
        }

        mat4s* local_matrix = allocator_alloc(animation_system->frame_allocator,
                                              sizeof(mat4s) * anim_inst->joint_count);
        mat4s* model_matrix = allocator_alloc(animation_system->frame_allocator,
                                              sizeof(mat4s) * anim_inst->joint_count);

        for (u32 local_idx = 0; local_idx < anim_inst->joint_count; local_idx++)
        {
            // Joint(N, t) = Translation(N, t) * Rotation(N, t) * Scale(N, t)

            local_matrix[local_idx] = glms_build_local_matrix(anim_inst->local_translation[local_idx],
                                                              anim_inst->local_rotation[local_idx],
                                                              anim_inst->local_scale[local_idx]);
        }

        model_matrix[0] = local_matrix[0];
        for (u32 model_idx = 1; model_idx < anim_inst->joint_count; model_idx++)
        {
            //Joint(N, t) = Parent(N, t) * Joint(N, t)
            u32 parent_index = animation_data->joints[model_idx].parent_idx;
            model_matrix[model_idx] = glms_mat4_mul(model_matrix[parent_index], local_matrix[model_idx]);
        }

        for (u32 final_idx = 0; final_idx < anim_inst->joint_count; final_idx++)
        {
            //Joint(N, t) = Joint(N, t) * InverseBindMatrix(N)
            //TODO: we have two copies of the data technically
            anim_inst->gpu_matrix[final_idx] = glms_mat4_mul(model_matrix[final_idx],
                                                                animation_data->inverse_bind_matrix[final_idx]
            );


            array_push(animation_system->skinned_matrix_array, &anim_inst->gpu_matrix[final_idx]);
        }
    }


    PROFILE_ZONE_END(animation_system_update)
}


