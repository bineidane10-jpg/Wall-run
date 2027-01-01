// Wall run: jump off a ledge beside a wall, hold R
#include "mods/service.hpp"
#include "mods/svc/hook.hpp"
#include "d/actor/d_a_alink.h"
#include "m_Do/m_Do_controller_pad.h"

DEFINE_MOD();
IMPORT_SERVICE(HookService, svc_hook);

DEFINE_HOOK(&daAlink_c::execute, LinkExecute);

static int sFrames = 0;
static float sHeight = 0.0f;
static int sAnimProc = -1;  // proc the run animation was started in, -1 = not running

static void afterLink(ModContext*, void* args, void*, void*) {
    daAlink_c* link = mods::arg<daAlink_c*>(args, 0);
    bool inAir = link->mProcID == daAlink_c::PROC_AUTO_JUMP ||
                 link->mProcID == daAlink_c::PROC_FALL;
    if (!inAir) {
        sFrames = 0;
        sAnimProc = -1;  // the game sets its own animation on landing
        return;
    }
    if (mDoCPd_c::getHoldR(PAD_1) && link->mLinkAcch.ChkWallHit() && sFrames < 60) {
        if (sFrames == 0) {
            sHeight = link->current.pos.y;
        }
        sFrames++;
        link->current.pos.y = sHeight;
        link->speed.y = 0.0f;
        link->mNormalSpeed = 20.0f;

        // ANM_COW_THROW_LEFT is replaced by wall_run_animation.dusk
        // Start once (calling every frame would freeze it on the first pose),
        // and again if the game switched from jumping to falling
        if (sAnimProc != link->mProcID) {
            link->setSingleAnimeBase(daAlink_c::ANM_COW_THROW_LEFT);
            sAnimProc = link->mProcID;
        }
    } else if (sAnimProc != -1) {
        link->setSingleAnimeBase(daAlink_c::ANM_JUMP);
        sAnimProc = -1;
    }
}

extern "C" {

MOD_EXPORT ModResult mod_initialize(ModError* error) {
    sFrames = 0;
    sAnimProc = -1;
    mods::hook::add_post<LinkExecute>(afterLink);
    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError* error) {
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError* error) {
    return MOD_OK;
}

}
