#ifndef Z_EN_GS_H
#define Z_EN_GS_H

#include "global.h"

struct EnGs;

typedef void (*EnGsActionFunc)(struct EnGs*, PlayState*);

#define ENGS_GET_TEXTID_OFFSET(thisx) ((thisx)->params & 0x1F)
#define ENGS_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 5) & 0x7F)
#define ENGS_GET_TYPE(thisx) (((thisx)->params >> 0xC) & 0xF)
#define ENGS_GETZ_UNK(thisx) ((this)->actor.world.rot.z)

// TODO actor has a flags parameter, needs mapping
#define FLAG_1 0x1
#define FLAG_DRAW_TRUSTER 0x2
#define FLAG_4 0x4 // part of rocket
#define FLAG_DRAW_CULL 0x8
#define FLAG_10 0x10 // part of rocket
#define FLAG_20 0x20 // unused ? 
#define FLAG_40 0x40 // unused ?
#define FLAG_80 0x80 // unused ?
#define FLAG_100 0x100 // part of rocket
#define FLAG_TALKING 0x200

// how is the stone reacting to player interaction
#define REACTION_CLOCK 0
#define REACTION_WOBBLE 1
#define REACTION_SQUISH 2
#define REACTION_STETCH_N_SPIN 3
#define REACTION_TAKEOFF 4
#define REACTION_SONG 5

#define COLOR_INDEX_NONE  0
#define COLOR_INDEX_GREEN 1 // sonata
#define COLOR_INDEX_RED   2 // lullaby
#define COLOR_INDEX_BLUE  3 // bossa nova

typedef enum {
    /* 0 */ ENGS_TYPE_MOON,
    /* 1 */ ENGS_TYPE_SONG_BIG,
    /* 2 */ ENGS_TYPE_SONG_SMALL,
    /* 3 */ ENGS_TYPE_NORMAL
} EnGsParam;

typedef struct EnGs {
    /* 0x000 */ Actor actor;
    /* 0x144 */ ColliderCylinder collider;
    /* 0x190 */ EnGsActionFunc actionFunc;
    /* 0x194 */ s8 songColorId;
    /* 0x195 */ u8 textIdOffset;
    /* 0x196 */ u8 switchFlag;
    /* 0x197 */ s8 timer197;
    /* 0x198 */ s16 gossipGrottoIndex; // 0-4, left to right, for the gossip grotto spawns
    /* 0x19A */ s16 flags;
    /* 0x19C */ s8 reaction;
    /* 0x19D */ u8 cutsceneStage;
    /* 0x19E */ Vec3s unk_19E[3];
    // the zero index appears to be wobble rotation, but why are they two in an array?
    /* 0x1B0 */ Vec3f unk_1B0[2];
    /* 0x1C8 */ UNK_TYPE1 unk1C8[0xC]; // unused: never referenced
    /* 0x1D4 */ s16 counter; // also a timer, damn it is this one of his actors?
    /* 0x1D6 */ UNK_TYPE1 unk1D6[0x6]; // unused; never referenced
    /* 0x1DC */ f32 unk_1DC;
    /* 0x1E0 */ f32 unk_1E0;
    /* 0x1E4 */ f32 unk_1E4;
    /* 0x1E8 */ f32 unk_1E8;
    /* 0x1EC */ f32 unk_1EC;
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ Color_RGB8 targetColor; // vague names
    /* 0x1F7 */ Color_RGB8 songColor; // why is this even saved to struct, this could have been a temp
    /* 0x1FA */ Color_RGB8 primColor;
    /* 0x200 */ f32 colorLerpFactor; // just goes into lerp
    /* 0x204 */ s32 unk204; // set in init, never read
    /* 0x208 */ s32 unk208; // set twice, never read
    /* 0x20C */ s32 getItemId;
    /* 0x210 */ u16 currentTextId;
    /* 0x212 */ s16 csIdList[2];
    /* 0x216 */ s16 motionBlurAlphaTarget;
    /* 0x218 */ s16 motionBlurAlpha;
    /* 0x21A */ s16 timer21A;
    /* 0x21C */ s16 quakeY;
    /* 0x21E */ s16 quakeDuration;
} EnGs; // size = 0x220

#endif // Z_EN_GS_H
