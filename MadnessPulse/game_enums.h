#ifndef GAME_ENUMS_H
#define GAME_ENUMS_H


//SAVE/LEVEL
//TODO: a string lookup table for the names
// keeps a list of mission names
typedef enum Level_Name
{
    Level_Name_None,
    Level_Name_Sandbox,

    Level_Name_Tutorial,
    Level_Name_Worshipper,
    Level_Name_BurningSoul,
    Level_Name_IceQueen,
    Level_Name_SunMoonTwin,
    Level_Name_BrotherInArms,
    Level_Name_BloodBrothers,
    Level_Name_HealSquad,
    Level_Name_Freezer,
    Level_Name_MetalStar,
    Level_Name_Abyssal,
    Level_Name_Slimes,
    Level_Name_CountDown,
    Level_Name_ReversalReversal,
    Level_Name_Angel,
    Level_Name_Demon,
    Level_Name_FusionMania,
    Level_Name_Persona,
    Level_Name_DisfiguredMass,
    Level_Name_InsanityProgenitor,
    Level_Name_Dancer,
    Level_Name_Player,
    Level_Name_Law,
    Level_Name_Shield,
    Level_Name_Time1,
    Level_Name_Time2,
    Level_Name_Time3,
    Level_Name_Time4,
    Level_Name_Time5,
    Level_Name_Tribe,
    Level_Name_Conjure,
    Level_Name_3SisterFather,
    Level_Name_MultiElemental,
    Level_Name_MPDrainer,
    Level_Name_BlackBloodStar,
    Level_Name_Planets,
    Level_Name_OuterGodsAngels,
    Level_Name_OuterGod,
    Level_Name_MAX,
} Level_Name;



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// UNIT//
typedef enum Character_Name
{
    Character_Name_Invalid,
    //DEBUG ENEMEIS
    Character_Name_Red_Jester,
    Character_Name_Clown,
    Character_Name_Puppet,
    Character_Name_Doll,

    //Players
    Character_Name_Madness_Progenitor,
    Character_Name_Madness_ButterFly,
    Character_Name_Madness_Wolf, //TODO: replace with something else
    Character_Name_Madness_Envoy,

    //
    Character_Name_Worshipper,

    //
    Character_Name_Burning_Soul,

    //
    Character_Name_Ice_Queen,

    //
    Character_Name_Sun_Twin,
    Character_Name_Moon_Twin,
    Character_Name_Sun_Envoy,
    Character_Name_Moon_Envoy,

    //
    Character_Name_Fusion_Mania,

    //
    Character_Name_Slime,

    //
    Character_Name_Metal_Star,

    //
    Character_Name_Persona,
    Character_Name_Mask_of_Fire,
    Character_Name_Mask_of_Ice,
    Character_Name_Mask_of_Blood,
    Character_Name_Mask_of_Poison,
    Character_Name_Mask_of_Heavenly,
    Character_Name_Mask_of_Abyss,

    //
    Character_Name_Dancer,

    //
    Character_Name_Outer_Angel,
    Character_Name_Outer_God,

    Character_Name_MAX
} Character_Name;


typedef enum Character_Type
{
    Character_Type_Player,
    Character_Type_Enemy,
} Character_Type;


typedef enum Character_State
{
    Character_State_Alive,
    Character_State_Dead,
    Character_State_Revive,
} Character_State;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ABILITIES //

typedef enum Ability_Component_Type
{
    Ability_Component_TYPE_INVALID,

    //GENERAL
    Ability_Component_TYPE_HEAL,
    Ability_Component_TYPE_HEAL_SETTER,
    Ability_Component_TYPE_HEAL_PERCENT,
    Ability_Component_TYPE_HEAL_TO_FULL,

    Ability_Component_TYPE_DRAIN,
    Ability_Component_TYPE_DRAIN_PERCENT,
    Ability_Component_TYPE_DRAIN_ALL,

    Ability_Component_Type_Damage,

    Ability_Component_TYPE_MP_ADD,
    Ability_Component_TYPE_MP_REMOVE,
    Ability_Component_TYPE_MP_FULL,
    Ability_Component_TYPE_MP_ZERO,

    Ability_Component_TYPE_ABILITY_ADDER,
    Ability_Component_TYPE_ABILITY_REMOVER,
    Ability_Component_TYPE_ABILITY_REMOVE_ALL,

    Ability_Component_TYPE_ACTION_ADD,
    Ability_Component_TYPE_ACTION_REMOVE,
    Ability_Component_TYPE_ACTION_CHANGE_PERMANENT,

    Ability_Component_TYPE_AUGMENT_CHANGE,


    Ability_Component_TYPE_CHARGE,

    Ability_Component_TYPE_CONJURE,
    // Ability_Component_TYPE_SUMMONER,


    Ability_Component_TYPE_RESISTANCE_CHANGE,


    Ability_Component_TYPE_STATUS_CHANGE,
    Ability_Component_TYPE_STATUS_THRESHOLD_CHANGE,

    //BOSS SPECIFIC

    //Custom
    Ability_Component_TYPE_ACTION_TRADE,


    Ability_Component_TYPE_MAX,
} Ability_Component_Type;


typedef enum Ability_Name
{
    Ability_Name_INVALID,

    //sort by missions

    //placeholder debug
    Ability_Name_DEBUG_STARTING_1,
    Ability_Name_DEBUG_STARTING_2,
    Ability_Name_DEBUG_STARTING_3,
    Ability_Name_DEBUG_STARTING_4,


    //test abilities components
    Ability_Name_HEAL,
    Ability_Name_HEAL_SETTER,
    Ability_Name_HEAL_PERCENT,
    Ability_Name_HEAL_TO_FULL,

    Ability_Name_DRAIN,
    Ability_Name_DRAIN_PERCENT,
    Ability_Name_DRAIN_ALL,

    Ability_Name_Damage,

    Ability_Name_DEBUG_MP_ADD,
    Ability_Name_DEBUG_MP_REMOVE,
    Ability_Name_DEBUG_MP_FULL,
    Ability_Name_DEBUG_MP_ZERO,

    Ability_Name_DEBUG_ABILITY_ADDER,
    Ability_Name_DEBUG_ABILITY_REMOVER,
    Ability_Name_DEBUG_ABILITY_REMOVE_ALL,

    Ability_Name_DEBUG_ACTION_ADD,
    Ability_Name_DEBUG_ACTION_REMOVE,

    Ability_Name_CHARGE,

    Ability_Name_CONJURE,
    Ability_Name_SUMMONER,


    //test abilities
    Ability_Name_DEBUG_HEAL,
    Ability_Name_DEBUG_DAMAGE,
    Ability_Name_DEBUG_DAMAGE_SELF_AND_ENEMY,

    Ability_Name_DEBUG_INSTAKILL_SELF,
    Ability_Name_DEBUG_INSTAKILL_TARGET,
    Ability_Name_DEBUG_INSTAKILL_PLAYERS,
    Ability_Name_DEBUG_INSTAKILL_ENEMYS,
    Ability_Name_DEBUG_INSTAKILL_ALL,

    Ability_Name_DEBUG_PASS_ALL_PLAYER_UNITS_TURNS,
    Ability_Name_DEBUG_GIVE_MYSELF_ACTIONS,
    Ability_Name_DEBUG_MADNESS,
    Ability_Name_DEBUG_INSANITY,
    Ability_Name_REVERSAL_TEST,
    Ability_Name_DEBUG_TURN_EFFECT,
    Ability_Name_DEBUG_POISON,

    // Starting abilties
    Ability_Name_Pass,

    //Mission rewards
    //mission 1
    //mission 2
    //mission 3


    //AI abilities


    Ability_Name_MAX,
} Ability_Name;


typedef enum Reversal_Duration
{
    Reversal_Duration_Once,
    Reversal_Duration_Casters_Turn, // resets when the casters turn begins
    Reversal_Duration_Permanent,
} Reversal_Duration;


typedef enum Ability_Target_Area
{
    Target_Area_Affect_Single_Target,
    Target_Area_Affect_Target_All,
} Ability_Target_Area;

typedef enum Ability_Target_Type
{
    Ability_Target_Type_Self,
    Ability_Target_Type_Allies,
    Ability_Target_Type_Enemies,
    Ability_Target_Type_Self_And_Allies,
    Ability_Target_Type_Self_And_Enemies,
    Ability_Target_Type_Allies_And_Enemies,
    Ability_Target_Type_All,
} Ability_Target_Type;


typedef enum Ability_Component_Target_Type
{
    Ability_Component_Target_Type_Target, //default, just use what the ability is using
    Ability_Component_Target_Type_Caster,
    Ability_Component_Target_Type_Allies,
    Ability_Component_Target_Type_Enemies,
    Ability_Component_Target_Type_All,
} Ability_Component_Target_Type;


typedef enum Ability_Primary_Type
{
    ABILITY_PRIMARY_TYPE_MADNESS,
    ABILITY_PRIMARY_TYPE_INSANITY,
} Ability_Primary_Type;

typedef enum Ability_Secondary_Type
{
    ABILITY_SECONDARY_TYPE_MADNESS,
    ABILITY_SECONDARY_TYPE_INSANITY,

    //all the damage based types
    ABILITY_SECONDARY_TYPE_FIRE,
    ABILITY_SECONDARY_TYPE_Physical,
    ABILITY_SECONDARY_TYPE_Fire,
    ABILITY_SECONDARY_TYPE_Ice,
    ABILITY_SECONDARY_TYPE_Poison,
    ABILITY_SECONDARY_TYPE_Blood,
    ABILITY_SECONDARY_TYPE_Heavenly,
    ABILITY_SECONDARY_TYPE_Abyss,

    ABILITY_SECONDARY_TYPE_MultiElemental,

    ABILITY_SECONDARY_TYPE_HEAL,
    ABILITY_SECONDARY_TYPE_MANA,
    ABILITY_SECONDARY_TYPE_REVERSAL,

    ABILITY_SECONDARY_TYPE_Conjure,

    //TODO: flesh out the rest of the types properly like if they are buffs or modifiers etc
    ABILITY_SECONDARY_TYPE_SpecialFlag,
    ABILITY_SECONDARY_TYPE_MAX,
} Ability_Secondary_Type;

typedef enum Ability_Overflow_Value_Type
{
    Ability_Overflow_Value_Type_Base, // 1.0
    Ability_Overflow_Value_Type_Created, // 0.2
    // reserve these for something else
    Ability_Overflow_Value_Type_Other1,
    Ability_Overflow_Value_Type_Other2,
    Ability_Overflow_Value_Type_Max,
} Ability_Overflow_Value_Type;

typedef enum Ability_Action_Cost_Type
{
    Ability_Action_Cost_Type_1,
    Ability_Action_Cost_Type_2,
    Ability_Action_Cost_Type_3,
    //idk if i would want more, like abilties that cost 10, its just annoying to set the number when their all the same basically
    Ability_Action_Cost_Type_Max,
} Ability_Action_Cost_Type;


typedef enum Ability_Activation_Type
{
    Ability_Activation_Type_Normal,
    Ability_Activation_Type_Reversal,
    Ability_Activation_Type_Turn,
} Ability_Activation_Type;

typedef enum Ability_Trigger_Target
{
    Ability_Trigger_Target_Caster,
    Ability_Trigger_Target_Target,
    Ability_Trigger_Target_Allies,
    Ability_Trigger_Target_Enemies,
    Ability_Trigger_Target_All,
} Ability_Trigger_Target;


typedef enum Element_Type
{
    Element_Type_Madness,
    Element_Type_Insanity,

    Element_Type_Physical,
    Element_Type_Fire,
    Element_Type_Ice,

    Element_Type_Poison,
    Element_Type_Blood,
    Element_Type_Heavenly,
    Element_Type_Abyss,

    //Element_Type_Colorless //kinda like almight, but the main point of it is that it gets around a lot of reversals
    //Element_Type_Psychic
    //Element_Type_Chaos, (the element of true randomness, also for the sequel)
    //Element_Type_Lightning, both of these are for the sequel, does spread damage basically
    //Element_Type_Wind, //
    //Element_Type_Time, //
    //Element_Type_God,
    Element_Type_MAX,
} Element_Type;


typedef enum Damage_Status_Type
{
    Damage_Status_Type_Dreamy,
    Damage_Status_Type_Low,
    Damage_Status_Type_Delusion,
    Damage_Status_Type_High,
    Damage_Status_Type_Visionary,
    Damage_Status_Type_Imaginary,

    Damage_Status_Type_Physical,
    Damage_Status_Type_MAX,

    /*
    ECS_Illusion UMETA(DisplayName = "Illusion"),
    ECS_Asphixiation UMETA(DisplayName = "Fogotten"),
    ECS_Demise UMETA(DisplayName = "Fogotten"),
    ECS_armageddon UMETA(DisplayName = "Fogotten"),
    ECS_lunacy UMETA(DisplayName = "lunacy"),
    */

    // Power scaling
    // Imaginary > Visionary > Heavy > Moderate > Competent > Weak > Brittle
    // Damage and Status
} Damage_Status_Type;


typedef enum Status_Change_Types
{
    Status_Change_Types_StatusAmount,
    Status_Change_Types_StatusPercent,
    Status_Change_Types_StatusToSpecificPercent,
    Status_Change_Types_StatusToZero,
} Status_Change_Types;

typedef enum Status_Threshold_Types
{
    Status_Threshold_Types_Threshold_Amount,
    Status_Threshold_Types_Threshold_Specific_Value,
    Status_Threshold_Types_Threshold_By_Multiplication,
    Status_Threshold_Types_MAX,
} Status_Threshold_Types;


typedef enum Charge_State
{
    Charge_State_Charge,
    Charge_State_HighCharge,
    Charge_State_MAX,
} Charge_State;


// probably won't use this, maybe for conjure or reversal checks
typedef enum Ability_Changer_Type
{
    Ability_Changer_Type_Add_Ability,
    Ability_Changer_Type_Remove_Ability,
    Ability_Changer_Type_MAX,
} Ability_Changer_Type;

typedef enum Action_Changer_Type
{
    Action_Changer_Type_ActionAdd,
    Action_Changer_Type_ActionRemove,
    Action_Changer_Type_MAX,
} Action_Changer_Type;

typedef enum High_Low_Type
{
    High_Low_Type_Low,
    High_Low_Type_High,
} High_Low_Type;


typedef enum Resistance_Type
{
    Resistance_Type_SuperWeak,
    Resistance_Type_Weak,
    Resistance_Type_Neutral,
    Resistance_Type_Strong,
    Resistance_Type_Resistant,
    // special types of resistances
    Resistance_Type_Redirect,
    Resistance_Type_Spread,
} Resistance_Type;

typedef enum Turn_Activation_Type
{
    Turn_Activation_Type_None,
    Turn_Activation_Type_Start,
    Turn_Activation_Type_End,
    Turn_Activation_Type_Start_End,
    Turn_Activation_Type_First_Start,
    Turn_Activation_Type_Final_End,
} Turn_Activation_Type;

typedef enum Conjure_Type
{
    Conjure_Type_IceDemon,
    Conjure_Type_MiracleDemon,
    Conjure_Type_DamageDemon,
    //TODO: add all the other ones I intend to have
    Conjure_Type_Max,
} Conjure_Type;

typedef enum Summoner_Type
{
    //NOTE: these are all temporary for testing
    Summoner_Type_Doll,
    Summoner_Type_RedJester,
    Summoner_Type_Clown,
    Summoner_Type_Puppet,
    //actual summons down here
    Summoner_Type_Max,
} Summoner_Type;

typedef enum Passive_Transfer_Type
{
    Passive_Transfer_Type_Caster_To_Target,
    Passive_Transfer_Type_Target_To_Caster,
} Passive_Transfer_Type;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Turn Based Game //

//NOTE: I dont have a decent name for this rn
typedef enum Madness_Pulse_Game_State
{
    Game_State_Enum_Main_Menu,
    Game_State_Enum_Turn_Based,
    Game_State_Load_Save,
    Game_State_New_Save,
    Game_State_Enum_Ability_Select,
    Game_State_Enum_Level_Select,
    Game_State_Settings,
    Game_State_Enum_MAX,
} Madness_Pulse_Game_State;


typedef enum Targeting_Direction
{
    Targeting_Direction_Left,
    Targeting_Direction_Right,
} Targeting_Direction;

typedef enum Turn_Initiative
{
    Turn_Initiative_Player,
    Turn_Initiative_Enemy,
} Turn_Initiative;

typedef enum Turn_Phase
{
    Turn_Phase_None,
    // Turn_Phase_Initializing,
    Turn_Phase_Turn_Start,
    Turn_Phase_Ability_Selection,
    Turn_Phase_Target_Select,
    Turn_Phase_Ability_Process,
    Turn_Phase_Queue_Process,
    Turn_Phase_Turn_End,
    Turn_Phase_Enemy_Turn,
    Turn_Phase_Enemy_Show_Decision_To_Player,
    Turn_Phase_Enemy_Execute_Abilties,

    Turn_Phase_Dialogue,
    Turn_Phase_Event, // might want to specify what type of event

    Turn_Phase_Battle_Over,
} Turn_Phase;



typedef enum Turn_Based_UI_States
{
    Game_UI_State_None,
    Game_UI_State_Battle_Log,
    Game_UI_State_Unit_Info,
    Game_UI_State_Fusion,
    Game_UI_State_System,
} Turn_Based_UI_States;

// Camera Perspective
//TODO: have this replace the current blueprint Camera Type
typedef enum Turned_Based_Camera_Type
{
    Turned_Based_Camera_Type_None,
    // for turn player
    Turned_Based_Camera_Type_TurnPlayerCamera,
    // who we are targeting and who is being damaged
    Turned_Based_Camera_Type_AllyTargetingCamera,
    Turned_Based_Camera_Type_EnemyTurnCamera,
    Turned_Based_Camera_Type_TargetEveryoneCamera,
    //Look at attacker
    Turned_Based_Camera_Type_AttackCamera,
} Turned_Based_Camera_Type;



// AI
//can always add more later

typedef enum AI_Consideration_Type
{
    AI_Consideration_Type_Invalid,
    AI_Consideration_Type_Heal,
    AI_Consideration_Type_Damage,
    AI_Consideration_Type_Max,
} AI_Consideration_Type;


//up to a child class if they want to use this
typedef enum AI_Target_Type
{
    AI_Target_Type_Ability,
    AI_Target_Type_Self,
    AI_Target_Type_Player,
    AI_Target_Type_AI_Units,
    AI_Target_Type_All,
} AI_Target_Type;

typedef enum AI_MultiTarget_Health_Bias
{
    AI_MultiTarget_Health_Bias_Lowest_Health,
    AI_MultiTarget_Health_Bias_highest_health,
    AI_MultiTarget_Health_Bias_average,
} AI_MultiTarget_Health_Bias;

typedef enum AI_Consideration_Sign
{
    AI_Consideration_Sign_Greater_Than,
    AI_Consideration_Sign_Less_Than,
} AI_Consideration_Sign;

typedef enum Consideration_Choice_Type
{
    Consideration_Choice_Type_Best, // best overall choice
    Consideration_Choice_Type_First, // first best choice
} Consideration_Choice_Typ;




typedef enum Turn_Based_Command_Type
{
    TURN_BASED_COMMAND_TYPE_ANIMATION_ATTACK,
    TURN_BASED_COMMAND_TYPE_ANIMATION_DEATH,
    TURN_BASED_COMMAND_TYPE_ANIMATION_FUSION,
    TURN_BASED_COMMAND_TYPE_ANIMATION_REVIVE,

    TURN_BASED_COMMAND_TYPE_TURN_PROCESS_ENEMY_AI,
    TURN_BASED_COMMAND_TYPE_TURN_END,
    TURN_BASED_COMMAND_TYPE_TURN_START,

    TURN_BASED_COMMAND_TYPE_CLEAR_REVERSAL,
    TURN_BASED_COMMAND_TYPE_CLEAR_STATUC_TRIGGER,
    TURN_BASED_COMMAND_TYPE_FAILED_ACTION,
    TURN_BASED_COMMAND_TYPE_NO_ACTION,

    TURN_BASED_COMMAND_TYPE_REVERSAL_PLAYBACK,
    TURN_BASED_COMMAND_TYPE_STATUS_TRIGGER_ACTION,
    TURN_BASED_COMMAND_TYPE_STATUS_TRIGGER_DISPLAY,
    TURN_BASED_COMMAND_TYPE_USE_ACTION,
    TURN_BASED_COMMAND_TYPE_VICTORY_CHECK,
}Turn_Based_Command_Type;
















#endif //GAME_ENUMS_H
