#ifndef COMMAND_H
#define COMMAND_H

#include "game_structs.h"
#include "logger.h"
#include "ring_queue.h"
#include "stack.h"
#include "str.h"


// typedef void (*fnptr_turn_based_command_execute)( Madness_Pulse_Game*);
// typedef void (*fnptr_turn_based_command_skip)(Madness_Pulse_Game*);


Turn_Based_Command_Handler* command_handler_init(Madness_Pulse_Game* game)
{
    Turn_Based_Command_Handler* ch = allocator_alloc(game->allocator, sizeof(Turn_Based_Command_Handler));
    return ch;
}
void command_handler_destroy(Madness_Pulse_Game* game)
{
    UNIMPLEMENTED();
    return;
}


void command_handler_execute_next_action(Turn_Based_Command_Handler* command_handler, Madness_Pulse_Game* game)
{
    if (ring_queue_is_empty(command_handler->command_queue)) return;

    ring_dequeue(command_handler->command_queue, command_handler->current_command);
    MASSERT(command_handler->current_command);

    //add to the stack only if we are not in the shipping build and we explicity want to push to the stack
    // if (!UUtilityFunctionLibrary::IsShippingBuild() && PushToStack)
    // {
    // ActionStack.Push(CurrentAction);
    // }

    stack_push(command_handler->command_stack, command_handler->current_command);


    command_handler->current_command->execute(game);

    // OnActionHandlerUpdate.Broadcast(ActionQueue, ActionStack);
}

void command_handler_empty_queue(Turn_Based_Command_Handler* command_handler)
{
    ring_queue_empty(command_handler->command_queue);
}


void command_handler_skip_action(Turn_Based_Command_Handler* command_handler, Madness_Pulse_Game* game)
{
    if (!command_handler->current_command) return;
    command_handler->current_command->skip(game);
}


void command_handler_empty_stack_memory(Turn_Based_Command_Handler* command_handler)
{
    stack_empty(command_handler->command_stack);
    // OnActionHandlerUpdate.Broadcast(ActionQueue, ActionStack);
}

void command_handler_debug_print(Turn_Based_Command_Handler* command_handler)
{
    for (int i = 0; i < command_handler->command_stack->num_items; i++)
    {
        Turn_Based_Command action;
        memcpy(&action, (u8*)command_handler->command_stack->data + (i * sizeof(Turn_Based_Command)), sizeof(Turn_Based_Command));
        DEBUG("index: %d, Action Name:", i);
        string_print(&action.name_type);
    }

    //TODO: print the queue

}

void command_handler_add_action(Turn_Based_Command_Handler* command_handler, Turn_Based_Command* command)
{
    MASSERT(command_handler)
    MASSERT(command)

    ring_enqueue(command_handler->command_queue, command);
    // OnActionHandlerUpdate.Broadcast(ActionQueue, ActionStack);
}

void command_handler_add_multiple_actions(Turn_Based_Command_Handler* command_handler, Array* command_array)
{
    MASSERT(command_handler)
    MASSERT(command_array)

    for (int i = 0; i < command_array->num_items; i++)
    {
        ring_enqueue(command_handler->command_queue, &array_get(command_array->data, i, Turn_Based_Command));
    }
    // OnActionHandlerUpdate.Broadcast(ActionQueue, ActionStack);
}



#endif //COMMAND_H
