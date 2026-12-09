#ifndef MADNESSENGINE_SHADER_GRAPH_H
#define MADNESSENGINE_SHADER_GRAPH_H


#define MADNESS_SHADER_GRAPH_NODE_WIDTH 75.0f
#define SLOT_SIZE 4u
#define SLOT_SsIZE 4u

typedef enum Shader_Type
{
    SHADER_TYPE_FLOAT,
    SHADER_TYPE_U32,
    SHADER_TYPE_I32,
    SHADER_TYPE_VEC2,
    SHADER_TYPE_VEC3,
    SHADER_TYPE_MAT3,
    SHADER_TYPE_MAT4,
    SHADER_TYPE_TEXTURE,
    SHADER_TYPE_MAX,
} Shader_Type;

const char* const shader_type_lookup[SHADER_TYPE_MAX] =
{
    [SHADER_TYPE_FLOAT] = "float",
    [SHADER_TYPE_U32] = "uint",
    [SHADER_TYPE_I32] = "int",
    [SHADER_TYPE_VEC2] = "vec2",
    [SHADER_TYPE_VEC3] = "vec3",
    [SHADER_TYPE_MAT3] = "mat3",
    [SHADER_TYPE_MAT4] = "mat4",
};

const char* const shader_type_io_lookup[SHADER_TYPE_MAX] =
{
    [SHADER_TYPE_FLOAT] = "float",
    [SHADER_TYPE_U32] = "flat uint",
    [SHADER_TYPE_I32] = "flat int",
    [SHADER_TYPE_VEC2] = "vec2",
    [SHADER_TYPE_VEC3] = "vec3",
    [SHADER_TYPE_MAT3] = "mat3",
    [SHADER_TYPE_MAT4] = "mat4",
};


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


typedef enum SG_Node_Type
{
    SG_NODE_CONSTANT,
    SG_NODE_ADD,
    SG_NODE_SUB,
    SG_NODE_MUL,
    SG_NODE_DIV,
    SG_NODE_MAX,
} SG_Node_Type;

const char* SG_Node_Type_lut[SG_NODE_MAX] =
{
    [SG_NODE_CONSTANT] = "SG_NODE_CONSTANT",
    [ SG_NODE_ADD] = "SG_NODE_ADD",
    [SG_NODE_SUB] = "SG_NODE_SUB",
    [SG_NODE_MUL] = "SG_NODE_MUL",
    [SG_NODE_DIV] = "SG_NODE_DIV",
};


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
    Shader_Type shader_type;
    Shader_Constant_Value constant_value;
    const char* display_name;
} SG_Node_Slot;


typedef struct SG_Node
{
    u32 id;

    u32 input_count;
    u32 output_count;

    SG_Node_Slot* input_slots;
    SG_Node_Slot* output_slots;

    const char* node_name;
} SG_Node;

typedef struct Madness_Shader_Graph
{
    bool imnodes_init_successful;
    // TODO: proper management of this
    int current_available_node_id;
    int current_available_link_id;
    int current_available_attribute_id;


    f32 node_width;

    Allocator* allocator;


    DYNAMIC_ARRAY_TYPE(SG_Link)* links;
    DYNAMIC_ARRAY_TYPE(SG_Node)* nodes;


    // SG_Node default_output_node;
} Madness_Shader_Graph;

//TODO: at some point dont make it a global static
static Madness_Shader_Graph* shader_graph;


Madness_Shader_Graph* madness_shader_graph_init(Memory_System* memory_system);
bool madness_shader_graph_shutdown(Memory_System* memory_system);

void madness_shader_graph_update();
void madness_shader_graph_settings();
void madness_shader_graph_ui_editor();

//node structure
void node_create(const char* display_name, const SG_Node_Slot* inputs, u32 inputs_size, const SG_Node_Slot* outputs,
                 u32 outputs_size);
void node_render(SG_Node* node);

//node types
void node_constant();
void node_add();
void node_sub();
void node_mul();
void node_div();





#endif //MADNESSENGINE_SHADER_GRAPH_H
