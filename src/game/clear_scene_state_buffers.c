#include "types.h"
#include "rnc/math/vector.h"

/* The level code copies the live state to the checkpoint and restores it on
   respawn. See jet_reset_camera and restore_or_clear_level_state for the
   fields, and evaluate_moby_animation_pose for the per-save-id flags. */
struct LevelState {
    s32          valid;
    u8           pad_04[0xC];
    Vec4f        position;
    Vec4f        rotation;
    u64          spawn_frame;
    u32          moby_word_80;
    s32          reverb_depth;
    u8           reverb_type;
    u8           reverb_delay;
    u8           reverb_feedback;
    u8           pad_43;
    s32          vehicle_mode;
    struct Moby *hero_moby;
    s32          requested_state;
    u8           moby_state[0x404]; /* 0x050: copied before the per-moby flags */
    u8           killed[0x7FF];     /* 0x454: indexed by moby save id */
    u8           pad_C53;
    s32          music_track; /* 0xC54: requested track or current primary track */
    u8           pad_C58[8];
};

extern void fill_transfer_words(void *, int, int) __asm__("FUN_001f97e8");
void        clear_scene_state_buffers(void) __asm__("FUN_00226f50");

/* One bit per moby save id, set when a kill is saved at a checkpoint. */
u32 killed_moby_bits[64] __asm__("D_001D63D0") = {0};

struct LevelState current_level_state __asm__("D_001D64D0") = {0};

struct LevelState saved_level_state __asm__("D_001D7130") = {0};

void clear_scene_state_buffers(void) {
    fill_transfer_words(&current_level_state, 0, sizeof(current_level_state));
    fill_transfer_words(&saved_level_state, 0, sizeof(saved_level_state));
    fill_transfer_words(killed_moby_bits, 0, sizeof(killed_moby_bits));
}

extern void func_00226F50(void) __attribute__((alias("FUN_00226f50")));
