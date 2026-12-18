#include "madness_shader_graph.h"

#include "madness_imgui.h"
#include "cimnodes/cimnodes.h"

Madness_Shader_Graph* madness_shader_graph_init(Memory_System* memory_system)
{
    shader_graph = memory_system_alloc(memory_system, sizeof(Madness_Shader_Graph*),
                                       MEMORY_SUBSYSTEM_EDITOR);

    shader_graph->allocator = memory_system_allocator_create(memory_system, KB(128),
                                                             MEMORY_SUBSYSTEM_EDITOR,
                                                             "Shader Graph ");


    shader_graph->node_width = MADNESS_SHADER_GRAPH_NODE_WIDTH;

    shader_graph->current_available_node_id = 0;
    shader_graph->current_available_link_id = 0;
    shader_graph->current_available_attribute_id = 0;


    shader_graph->imnodes_init_successful = true;
    if (!imnodes_context)
    {
        shader_graph->imnodes_init_successful = false;
    }

    // _dynamic_array_create_vallocator(&shader_graph->links, sizeof(SG_Link), 100, 1000);
    shader_graph->links = dynamic_array_create_allocator(SG_Link, 100, shader_graph->allocator);
    shader_graph->nodes = dynamic_array_create_allocator(SG_Node, 100, shader_graph->allocator);
    return shader_graph;
}

bool madness_shader_graph_shutdown(Memory_System* memory_system)
{
    memory_system_memory_free(memory_system, shader_graph, MEMORY_SUBSYSTEM_EDITOR);

    return true;
}

void madness_shader_graph_settings()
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

        ImGui_SeparatorText("Testing Buttons");

        if (ImGui_Button("Generate Shader"))
        {
            //TODO:
        }
    }
    ImGui_End();
}

void madness_shader_graph_ui_editor()
{
    ImGui_Begin("Shader Graph Editor", 0, 0);
    {
        static SG_Node_Type selected_node_type;
        ImGui_ComboChar("Node Type", &selected_node_type, SG_Node_Type_lut, ARRAY_SIZE(SG_Node_Type_lut));

        ImGui_SeparatorText("Node Param");

        switch (selected_node_type)
        {
        case SG_NODE_CONSTANT:
            static Shader_Type constant_type;
            static Shader_Constant_Value constant_value;

            ImGui_ComboChar("constant_type", (int*)&constant_type, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));
            //TODO: switch on the type to get the value
            // ImGui_ComboChar("constant_type", &constant_type, &shader_type_lookup, ARRAY_SIZE(shader_type_lookup));

            break;
        case SG_NODE_ADD:

            static Shader_Type add_constant_type1;
            static Shader_Type add_constant_type2;
            ImGui_ComboChar("add constant type 1", (int*)&add_constant_type1, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));
            ImGui_ComboChar("add constant type 2", (int*)&add_constant_type2, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));

            break;
        case SG_NODE_SUB:
            static Shader_Type sub_constant_type1;
            static Shader_Type sub_constant_type2;
            ImGui_ComboChar("sub constant type 1", (int*)&sub_constant_type1, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));
            ImGui_ComboChar("sub constant type 2", (int*)&sub_constant_type2, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));


            break;
        case SG_NODE_MUL:
            static Shader_Type mul_constant_type1;
            static Shader_Type mul_constant_type2;
            ImGui_ComboChar("mul constant type 1", (int*)&mul_constant_type1, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));
            ImGui_ComboChar("mul constant type 2", (int*)&mul_constant_type2, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));

            break;
        case SG_NODE_DIV:
            static Shader_Type div_constant_type1;
            static Shader_Type div_constant_type2;
            ImGui_ComboChar("div constant type 1", (int*)&div_constant_type1, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));
            ImGui_ComboChar("div constant type 2", (int*)&div_constant_type2, (const char* const*)&shader_type_lookup,
                            ARRAY_SIZE(shader_type_lookup));


            break;
        case SG_NODE_MAX:
            MASSERT_FALSE()
            break;
        }


        ImGui_SeparatorText("Node Options");
        if (ImGui_Button("add node"))
        {
            switch (selected_node_type)
            {
            case SG_NODE_CONSTANT:
                node_constant();
                break;
            case SG_NODE_ADD:
                node_add();
                break;
            case SG_NODE_SUB:
                node_sub();
                break;
            case SG_NODE_MUL:
                node_mul();
                break;
            case SG_NODE_DIV:
                node_div();
                break;
            case SG_NODE_MAX:
                MASSERT_FALSE()
                break;
            }
        }
    }
    ImGui_End();
}


void madness_shader_graph_update()
{
    madness_shader_graph_settings();
    madness_shader_graph_ui_editor();


    imnodes_BeginNodeEditor();
    {
        //render nodes
        for (u32 i = 0; i < shader_graph->nodes->num_items; i++)
        {
            SG_Node node = dynamic_array_get(shader_graph->nodes, i, SG_Node);
            node_render(&node);
        }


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
                i--;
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
    ImGui_TextUnformatted(node->node_name);
    imnodes_EndNodeTitleBar();

    static float temp1 = 1.0f;
    static float temp2 = 1.0f;

    //inputs
    for (u32 i = 0; i < node->input_count; i++)
    {
        SG_Node_Slot* islot = &node->input_slots[i];
        imnodes_BeginInputAttribute((int)islot->id, ImNodesPinShape_CircleFilled);
        ImGui_TextUnformatted(islot->display_name);
        ImGui_SetNextItemWidth(shader_graph->node_width);
        ImGui_PushIDInt(islot->id);
        ImGui_InputFloat(islot->display_name, &islot->constant_value.f32); // TODO:
        ImGui_PopID();
        imnodes_EndInputAttribute();
    }

    //outputs
    for (u32 i = 0; i < node->output_count; i++)
    {
        SG_Node_Slot* oslot = &node->output_slots[i];
        imnodes_BeginOutputAttribute((int)oslot->id, ImNodesPinShape_CircleFilled);
        ImGui_TextUnformatted(oslot->display_name);
        ImGui_SetNextItemWidth(shader_graph->node_width);
        ImGui_PushIDInt(oslot->id);
        ImGui_InputFloat(oslot->display_name, &oslot->constant_value.f32); // TODO:
        ImGui_PopID();
        imnodes_EndOutputAttribute();
    }


    imnodes_EndNode();
}


void node_add_input(SG_Node* node, const char* display_name, const Shader_Type type, const Shader_Constant_Value value)
{
    SG_Node_Slot* input = &node->input_slots[node->input_count];
    input->id = shader_graph->current_available_attribute_id++;
    input->display_name = c_string_duplicate_allocator(display_name, shader_graph->allocator);
    input->shader_type = type;
    input->constant_value = value;


    node->input_count++;
}

void node_add_output(SG_Node* node, const char* display_name, Shader_Type type)
{
    SG_Node_Slot* output = &node->output_slots[node->output_count];
    output->id = shader_graph->current_available_attribute_id++;
    output->display_name = c_string_duplicate_allocator(display_name, shader_graph->allocator);
    output->shader_type = type;
    output->constant_value.f32 = 0; // TODO: should be a switch based on type

    node->output_count++;
}

void node_finalize(SG_Node* node)
{
    dynamic_array_push(shader_graph->nodes, node);
}


void node_create(const char* display_name, const SG_Node_Slot* inputs, const u32 inputs_size,
                 const SG_Node_Slot* outputs, const u32 outputs_size)
{
    SG_Node node;
    node.id = shader_graph->current_available_node_id++;
    node.input_count = inputs_size;
    node.output_count = outputs_size;
    node.node_name = c_string_duplicate_allocator(display_name, shader_graph->allocator);

    node.input_slots = allocator_alloc(shader_graph->allocator, inputs_size * sizeof(SG_Node_Slot));
    node.output_slots = allocator_alloc(shader_graph->allocator, outputs_size * sizeof(SG_Node_Slot));


    for (u32 i = 0; i < inputs_size; i++)
    {
        SG_Node_Slot in_param_inputs = inputs[i];
        SG_Node_Slot* node_inputs = &node.input_slots[i];

        node_inputs->id = shader_graph->current_available_attribute_id++;
        node_inputs->display_name = c_string_duplicate_allocator(in_param_inputs.display_name, shader_graph->allocator);
        node_inputs->shader_type = in_param_inputs.shader_type;
        node_inputs->constant_value = in_param_inputs.constant_value;
    }

    for (u32 i = 0; i < outputs_size; i++)
    {
        SG_Node_Slot in_param_outputs = outputs[i];
        SG_Node_Slot* node_outputs = &node.output_slots[i];

        node_outputs->id = shader_graph->current_available_attribute_id++;
        node_outputs->display_name = c_string_duplicate_allocator(in_param_outputs.display_name,
                                                                  shader_graph->allocator);
        node_outputs->shader_type = in_param_outputs.shader_type;
        node_outputs->constant_value = in_param_outputs.constant_value;
    }

    dynamic_array_push(shader_graph->nodes, &node);
}


void node_constant()
{
    SG_Node_Slot outputs[] = {
        {.id = 0, .display_name = "output", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 0.0f},
    };

    node_create("constant", NULL, 0, outputs, ARRAY_SIZE(outputs));
}

void node_add()
{
    SG_Node_Slot inputs[] = {
        {.id = 0, .display_name = "val1", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 1.0f,},
        {.id = 0, .display_name = "val2", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 5.0f,},
    };
    SG_Node_Slot outputs[] = {
        {.id = 0, .display_name = "output", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 0.0f},
    };

    node_create("add", inputs, ARRAY_SIZE(inputs), outputs, ARRAY_SIZE(outputs));
}

void node_sub()
{
    SG_Node_Slot inputs[] = {
        {.id = 0, .display_name = "val1", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 1.0f,},
        {.id = 0, .display_name = "val2", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 5.0f,},
    };
    SG_Node_Slot outputs[] = {
        {.id = 0, .display_name = "output", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 0.0f},
    };

    node_create("sub", inputs, ARRAY_SIZE(inputs), outputs, ARRAY_SIZE(outputs));
}

void node_mul()
{
    SG_Node_Slot inputs[] = {
        {.id = 0, .display_name = "val1", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 1.0f,},
        {.id = 0, .display_name = "val2", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 5.0f,},
    };
    SG_Node_Slot outputs[] = {
        {.id = 0, .display_name = "output", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 0.0f},
    };

    node_create("mul", inputs, ARRAY_SIZE(inputs), outputs, ARRAY_SIZE(outputs));
}

void node_div()
{
    SG_Node_Slot inputs[] = {
        {.id = 0, .display_name = "val1", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 1.0f,},
        {.id = 0, .display_name = "val2", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 5.0f,},
    };
    SG_Node_Slot outputs[] = {
        {.id = 0, .display_name = "output", .shader_type = SHADER_TYPE_FLOAT, .constant_value.f32 = 0.0f},
    };

    node_create("div", inputs, ARRAY_SIZE(inputs), outputs, ARRAY_SIZE(outputs));
}
