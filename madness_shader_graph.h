#ifndef MADNESSENGINE_SHADER_GRAPH_H
#define MADNESSENGINE_SHADER_GRAPH_H


#include "madness_imgui.h"
#include "cimnodes/cimnodes.h"


#define MADNESS_SHADER_GRAPH_NODE_WIDTH 75.0f

typedef enum Shader_Type
{
    SHADER_TYPE_U32,
    SHADER_TYPE_I32,
    SHADER_TYPE_FLOAT,
    SHADER_TYPE_VEC2,
    SHADER_TYPE_VEC3,
    SHADER_TYPE_MAT3,
    SHADER_TYPE_MAT4,
    SHADER_TYPE_TEXTURE,
    SHADER_TYPE_MAX,
} Shader_Type;

const char* shader_type_lookup[SHADER_TYPE_MAX] =
{
    [SHADER_TYPE_U32] = "uint",
    [SHADER_TYPE_I32] = "int",
    [SHADER_TYPE_FLOAT] = "float",
    [SHADER_TYPE_VEC2] = "vec2",
    [SHADER_TYPE_VEC3] = "vec3",
    [SHADER_TYPE_MAT3] = "mat3",
    [SHADER_TYPE_MAT4] = "mat4",
};

const char* shader_type_io_lookup[SHADER_TYPE_MAX] =
{
    [SHADER_TYPE_U32] = "flat uint",
    [SHADER_TYPE_I32] = "flat int",
    [SHADER_TYPE_FLOAT] = "float",
    [SHADER_TYPE_VEC2] = "vec2",
    [SHADER_TYPE_VEC3] = "vec3",
    [SHADER_TYPE_MAT3] = "mat3",
    [SHADER_TYPE_MAT4] = "mat4",
};

typedef enum Shader_Operation
{
    SHADER_Operation_Addition,
    SHADER_Operation_Subtract,
    SHADER_Operation_Multiply,
    SHADER_Operation_Divide,
    SHADER_Operation_Texture_Blend,
} Shader_Operation;

typedef enum Shader_Stage
{
    SHADER_STAGE_VERTEX,
    SHADER_STAGE_FRAGMENT,
    SHADER_STAGE_TESSELATION,
    // SHADER_STAGE_GEOMETRY, // this is never going to be used
    // SHADER_STAGE_COMPUTE, // ideally compute shaders these should just be hand written and not generated
    SHADER_STAGE_MAX,
} Shader_Stage;

typedef enum BUFFER_LAYOUT_TYPE
{
    BUFFER_LAYOUT_st140, // structs rounds up alignments to 16 bytes
    BUFFER_LAYOUT_st430,
    BUFFER_LAYOUT_scalar, //use until performance becomes an issue, then align structs properly
} BUFFER_LAYOUT_TYPE;


typedef union Shader_Constant_Value
{
    u32 u32;
    f32 f32;
    vec2s vec2;
    vec3s vec3;
    vec4s vec4;
    mat3s mat3;
    mat4s mat4;
} Shader_Constant_Value;


typedef struct SG_Shader_Constant
{
    Shader_Type type;
    Shader_Constant_Value value;
} SG_Shader_Constant;

typedef struct SG_Link
{
    int id;
    int start_attr;
    int end_attr;
} SG_Link;

typedef struct SG_Node_Slot
{
    //NOTE: for ergonomic reasons, im not making them SOA's
    u32 id;
    Shader_Type shader_types;
    const char* display_name;
} SG_Node_Slot;

typedef struct SG_Node
{
    u32 id;
    const char* node_name;

    SG_Node_Slot* input_slots;
    u32 input_count;

    SG_Node_Slot* output_slots;
    u32 output_count;
} SG_Node;

typedef struct Madness_Shader_Graph
{
    bool imnodes_init_successful;
    int current_available_link_id; // TODO: proper management of this


    f32 node_width;

    Allocator* allocator;


    DYNAMIC_ARRAY_TYPE(SG_Link)* links;
} Madness_Shader_Graph;

//TODO: at some point dont make it a global static
static Madness_Shader_Graph* shader_graph;


Madness_Shader_Graph* madness_shader_graph_init(Memory_System* memory_system)
{
    shader_graph = memory_system_alloc(memory_system, sizeof(Madness_Shader_Graph*),
                                       MEMORY_SUBSYSTEM_EDITOR);

    shader_graph->allocator = memory_system_allocator_create(memory_system, KB(16),
                                                             MEMORY_SUBSYSTEM_EDITOR,
                                                             "Shader Graph ");


    shader_graph->node_width = MADNESS_SHADER_GRAPH_NODE_WIDTH;


    shader_graph->imnodes_init_successful = true;
    if (!imnodes_context)
    {
        shader_graph->imnodes_init_successful = false;
    }

    // _dynamic_array_create_vallocator(&shader_graph->links, sizeof(SG_Link), 100, 1000);
    shader_graph->links = dynamic_array_create_allocator(SG_Link, 100, shader_graph->allocator);

    return shader_graph;
}

bool madness_shader_graph_shutdown(Memory_System* memory_system)
{
    memory_system_memory_free(memory_system, shader_graph, MEMORY_SUBSYSTEM_EDITOR);

    return true;
}


void madness_shader_graph_update()
{
    ImGui_Begin("Shader Graph Settings", 0, 0);
    {
        ImGui_SeparatorText("Settings");

        if (ImGui_Button("Save"))
        {
            // save();
        }

        if (ImGui_Button("Load"))
        {
            // load();
        }
        ImGui_InputFloat("Node Width", &shader_graph->node_width);
    }
    ImGui_End();


    imnodes_BeginNodeEditor();
    {
        imnodes_BeginNode(1);
        // inputs
        imnodes_BeginInputAttribute(0, ImNodesPinShape_CircleFilled);
        ImGui_Text("input pin");
        imnodes_EndInputAttribute();

        imnodes_BeginInputAttribute(465, ImNodesPinShape_CircleFilled);
        ImGui_Text("input pin 2");
        static float wow;
        ImGui_InputFloat("value", &wow);
        imnodes_EndInputAttribute();

        // if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
        // {
        //     ImNodes::BeginInputAttribute(987);
        //     ImGui::Text("input pin 2");
        //     ImNodes::EndInputAttribute();
        // }
        imnodes_BeginOutputAttribute(6547, ImNodesPinShape_CircleFilled);

        // ImGui::Text("Out Value");

        ImGui_SetNextItemWidth(shader_graph->node_width);
        int temp_t = 15;
        ImGui_InputInt("Add_Output", &temp_t);

        imnodes_EndInputAttribute();
        imnodes_EndNode();

        imnodes_BeginNode(2);
        // inputs
        imnodes_BeginInputAttribute(1, ImNodesPinShape_CircleFilled);
        ImGui_Text("input pin");
        imnodes_EndInputAttribute();

        imnodes_BeginInputAttribute(45687, ImNodesPinShape_CircleFilled);
        ImGui_Text("input pin 2");
        static float zong;
        ImGui_InputFloat("value", &zong);
        imnodes_EndInputAttribute();

        // if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
        // {
        //     ImNodes::BeginInputAttribute(987);
        //     ImGui::Text("input pin 2");
        //     ImNodes::EndInputAttribute();
        // }
        imnodes_BeginOutputAttribute(6547, ImNodesPinShape_CircleFilled);

        // ImGui::Text("Out Value");

        ImGui_SetNextItemWidth(shader_graph->node_width);
        int temp_ts = 64.;
        ImGui_InputInt("Add_Output", &temp_t);

        imnodes_EndInputAttribute();


        imnodes_EndNode();


        for (u32 i = 0; i < shader_graph->links->num_items; i++)
        {
            SG_Link link = dynamic_array_get(shader_graph->links, i, SG_Link);
            imnodes_Link(link.id, link.start_attr, link.end_attr);
        }
    }
    imnodes_MiniMap(0.2f, ImNodesMiniMapLocation_TopRight, 0, 0);
    imnodes_EndNodeEditor();


    int start_attr, end_attr;
    // imnodes_IsLinkCreated_IntPtr(); // this gives us back attribute ids as well
    if (imnodes_IsLinkCreated_BoolPtr(&start_attr, &end_attr, 0))
    {
        SG_Link link = {
            .id = shader_graph->current_available_link_id++,
            .start_attr = start_attr,
            .end_attr = end_attr,
        };
        dynamic_array_push(shader_graph->links, &link);
    }

    //check destroyed links
    int link_id = {0};
    if (imnodes_IsLinkDestroyed(&link_id)) // user dragged a link off a pin
    {
        for (u32 i = 0; i < shader_graph->links->num_items; i++)
        {
            SG_Link link = dynamic_array_get(shader_graph->links, i, SG_Link);

            if (link.id == link_id)
            {
                dynamic_array_remove_swap(shader_graph->links, i);
            }
        }
    }
}


void node_render(SG_Node* node)
{
    imnodes_BeginNode((int)node->id);

    //title bar
    imnodes_BeginNodeTitleBar();
    // ImGui_TextUnformatted(node->node_name);
    ImGui_TextUnformatted("test");
    imnodes_EndNodeTitleBar();

    static float temp1 = 1.0f;
    static float temp2 = 1.0f;

    //inputs
    for (u32 i = 0; i < node->input_count; i++)
    {
        imnodes_BeginInputAttribute((int)node->input_slots[i].id, ImNodesPinShape_CircleFilled);
        ImGui_TextUnformatted(node->input_slots[i].display_name);
        ImGui_InputFloat("f32", &temp1); // TODO:
        imnodes_EndInputAttribute();
    }

    //outputs
    for (u32 i = 0; i < node->output_count; i++)
    {
        imnodes_BeginOutputAttribute((int)node->output_slots[i].id, ImNodesPinShape_CircleFilled);
        ImGui_TextUnformatted(node->output_slots[i].display_name);
        ImGui_InputFloat("f32 - 2", &temp2); // TODO:
        imnodes_EndOutputAttribute();
    }

    imnodes_EndNode();
}


void node_create(const char* name, SG_Node_Slot* inputs, u32 input_size, SG_Node_Slot* ouputs, u32 ouputs_size)
{
}


void add_node()
{
    SG_Node_Slot inputs[] = {
        (SG_Node_Slot){.shader_types = SHADER_TYPE_FLOAT, .display_name = "value 1"},
        (SG_Node_Slot){.shader_types = SHADER_TYPE_FLOAT, .display_name = "value 2"},
    };

    SG_Node_Slot ouputs[] = {
        (SG_Node_Slot){.shader_types = SHADER_TYPE_FLOAT, .display_name = "output"},
    };

    node_create("add", inputs, ARRAY_SIZE(inputs), ouputs, ARRAY_SIZE(ouputs));
}


#endif //MADNESSENGINE_SHADER_GRAPH_H
