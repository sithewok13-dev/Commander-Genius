// Keen for iOS: the touch controls' engine side (see KeenTouch.h).
// Tells the overlay which mode the game is in, hands the overlay's buttons
// to the engine as its own input commands (the same ones the keyboard and a
// game controller press), and runs the sithewok cheat.

#include "KeenTouch.h"
#include "KeenTouchView.h"

#include <base/CInput.h>
#include <base/GsTimer.h>
#include <engine/core/CBehaviorEngine.h>
#include <engine/core/menu/SaveMenu.h>
#include <engine/core/menu/LoadMenu.h>
#include <widgets/GsMenuController.h>
#include <base/GsEventContainer.h>
#include <SDL.h>

#include <algorithm>
#include <cctype>
#include <string>

// Keen Dreams' side (RefKeen: src/engine/refkeen/kdreams/kd_play.cpp and
// id_us.cpp), marked KEEN_IOS_TOUCH there
extern "C" {
void KeenDreams_TouchCheat(int god, int jump, int noclip);
void KeenDreams_TouchSaveLoad(int what);
bool US_TouchHasQuickSave(void);
}

namespace
{
int sSeenMode = KT_MODE_NONE;
int sPollsUnseen = 1000;
// Keen Dreams is being played: its last level or map mode was Dreams'. Kept
// through KT_MODE_WRIST, which Dreams' "Try Again / Exit" box shares with
// Keen 4-6's wrist computer, so the cheat knows which game that box is.
bool sDreams = false;
// The sithewok cheat in Keen Dreams (Keen 1-6's is gBehaviorEngine.mCheatmode)
bool sDreamsGod = false, sDreamsJump = false, sDreamsNoclip = false;
unsigned int sLastCommands = 0;
unsigned int sPendingPulses = 0;
SDL_atomic_t sAway;        // the app isn't active (another app, the home screen, a call)
bool sWatching = false;

// The app going away and coming back (SDL sends these from UIKit's callbacks)
int SDLCALL AppEvents(void *, SDL_Event *e)
{
    switch (e->type)
    {
    case SDL_APP_WILLENTERBACKGROUND:
        SDL_AtomicSet(&sAway, 1);
        break;
    case SDL_APP_DIDENTERFOREGROUND:
        SDL_AtomicSet(&sAway, 0);
        break;
    default:
        break;
    }
    return 1;
}

// How many polls the game may go without reporting its mode before the
// overlay hides (a menu has opened, or a cut scene started). Counted in polls,
// not time: every poll is followed by one game step (GsApp.cpp), so a slow
// load or a hitch doesn't hide the controls.
constexpr int kModeTimeoutPolls = 8;

struct CommandMap { unsigned int bit; int command; };
const CommandMap kCommands[] = {
    { KT_CMD_LEFT, IC_LEFT },           { KT_CMD_RIGHT, IC_RIGHT },
    { KT_CMD_UP, IC_UP },               { KT_CMD_DOWN, IC_DOWN },
    { KT_CMD_JUMP, IC_JUMP },           { KT_CMD_POGO, IC_POGO },
    { KT_CMD_FIRE, IC_FIRE },           { KT_CMD_STATUS, IC_STATUS },
    { KT_CMD_QUICKSAVE, IC_QUICKSAVE }, { KT_CMD_QUICKLOAD, IC_QUICKLOAD },
    { KT_CMD_MENU, IC_BACK },
};
}

extern "C" void KeenTouch_SeenMode(int mode)
{
    sSeenMode = mode;
    sPollsUnseen = 0;
    if (mode != KT_MODE_WRIST)
        sDreams = (mode == KT_MODE_DREAMS_LEVEL || mode == KT_MODE_DREAMS_MAP);
}

// Keen 1-3 or 4-6 started from the launcher (KeenEngine::start): not Keen
// Dreams any more, even before its first level or map is reported
extern "C" void KeenTouch_GameStarted(void)
{
    sDreams = false;
}

extern "C" void KeenTouch_ApplyInput(void)
{
    if (!sWatching)
    {
        SDL_AddEventWatch(AppEvents, nullptr);
        sWatching = true;
    }

    int mode = (sPollsUnseen < kModeTimeoutPolls) ? sSeenMode : KT_MODE_NONE;
    // The game reported its mode in the last step or the one before: it is
    // playing now, not in a menu that has just opened over it
    const bool playingNow = sPollsUnseen < 2;
    sPollsUnseen++;

    // While the app is in the background the game stands still: nothing
    // held, nothing drawn, the game's clock not running. Back in a level or
    // on a map, it comes back to the game's menu (paused), not straight into
    // the action. Back on the wrist computer (or Keen Dreams' "Try Again /
    // Exit" box) it stays as it was: the game is already held still behind
    // it, and the menu command is the wrist computer's own back (it would
    // close it, or go back to its main page, and play would carry on).
    if (SDL_AtomicGet(&sAway))
    {
        for (const auto &c : kCommands)
        {
            if (sLastCommands & c.bit)
                gInput.setCommand(0, c.command, false);
        }
        sLastCommands = 0;
        KeenTouchView_Frame(KT_MODE_NONE); // lets go of every touch
        while (SDL_AtomicGet(&sAway))
        {
            SDL_PumpEvents();
            timerDelay(50); // in UIKit's run loop, not asleep (GsTimer.cpp)
        }
        gTimer.setLogicReset(true);
        if (mode != KT_MODE_NONE && mode != KT_MODE_WRIST)
            sPendingPulses |= KT_CMD_MENU;
        mode = KT_MODE_NONE;
    }

    unsigned int now = KeenTouchView_Frame(mode) | sPendingPulses;
    sPendingPulses = 0;

    // Keen Dreams: SAVE and LOAD go to its own menu (RefKeen's), which has
    // one page for both: a tap opens it there, a hold quick saves or quick
    // loads through it (kd_play.cpp, id_us.cpp). Only while it is playing
    // (not in its menu, which the controls outlive by a few frames).
    const unsigned int saveLoad = KT_CMD_SAVEMENU | KT_CMD_LOADMENU | KT_CMD_QUICKSAVE | KT_CMD_QUICKLOAD;
    if (sDreams && (mode == KT_MODE_DREAMS_LEVEL || mode == KT_MODE_DREAMS_MAP) && (now & saveLoad))
    {
        if (playingNow)
        {
            if (now & KT_CMD_QUICKSAVE)
                KeenDreams_TouchSaveLoad(3);
            else if (now & KT_CMD_QUICKLOAD)
            {
                if (US_TouchHasQuickSave())
                    KeenDreams_TouchSaveLoad(4);
                else
                    KeenTouchView_Message("No quick save yet");
            }
            else
                KeenDreams_TouchSaveLoad((now & KT_CMD_SAVEMENU) ? 1 : 2);
        }
        now &= ~saveLoad;
    }

    // A tap on SAVE or LOAD opens the game's own save / load menu, styled
    // for the game being played (Keen 1-3 or Keen 4-6)
    // Only when no menu is open already (a quick second tap must not stack
    // a second menu, and the controls stay up a few frames after one opens)
    if ((now & (KT_CMD_SAVEMENU | KT_CMD_LOADMENU)) && gMenuController.empty())
    {
        const Style style = (gBehaviorEngine.getEpisode() <= 3) ? Style::VORTICON : Style::GALAXY;
        if (now & KT_CMD_SAVEMENU)
            gEventManager.add(new OpenMenuEvent(new CSaveMenu(style)));
        else
            gEventManager.add(new OpenMenuEvent(new CLoadMenu(style)));
    }
    now &= ~(unsigned int)(KT_CMD_SAVEMENU | KT_CMD_LOADMENU);

    // Only what changed is written, so the keyboard and a game controller
    // keep working alongside the touches. A pulse (a tap, a finished hold)
    // is pressed for one poll and released on the next.
    const unsigned int changed = now ^ sLastCommands;
    for (const auto &c : kCommands)
    {
        if (changed & c.bit)
            gInput.setCommand(0, c.command, (now & c.bit) != 0);
    }
    sLastCommands = now;
}

// sithewok: everything at once (all items, keys and ammo; in Keen 1-3 also
// the pogo stick and 5 lives) and invincibility. "sithewok noclip" walks
// through walls (on a map: anywhere, to any level; in Keen 1-3 the engine
// does this on the map only), "sithewok jump" jumps without limit (Keen 1-3:
// on the pogo), "sithewok off" ends invincibility, noclip and jump (the
// items are kept). In Keen Dreams, on its own debug cheats (kd_play.cpp):
// god mode and 99 boobus bombs, flower power and keys, kept full while on;
// noclip on the map only; endless jumping.
extern "C" int KeenTouch_CheatTyped(const char *text)
{
    std::string s(text ? text : "");
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char ch) { return std::tolower(ch); });
    s.erase(0, s.find_first_not_of(" \t"));
    s.erase(s.find_last_not_of(" \t") + 1);

    auto &cheat = gBehaviorEngine.mCheatmode;
    // Keen Dreams runs on different code (RefKeen), with a cheat of its own
    // (in its levels, on its map and in its "Try Again / Exit" box)
    if (sDreams && s.rfind("sithewok", 0) == 0)
    {
        if (s == "sithewok")
        {
            sDreamsGod = true;
            KeenTouchView_Message("sithewok: 99 bombs, flower power and keys, kept full, and invincible");
        }
        else if (s == "sithewok noclip")
        {
            sDreamsNoclip = !sDreamsNoclip;
            KeenTouchView_Message(sDreamsNoclip ? "sithewok: walk through walls ON (Keen Dreams: on the map only)" : "sithewok: walk through walls OFF");
        }
        else if (s == "sithewok jump")
        {
            sDreamsJump = !sDreamsJump;
            KeenTouchView_Message(sDreamsJump ? "sithewok: endless jumping ON" : "sithewok: endless jumping OFF");
        }
        else if (s == "sithewok off")
        {
            sDreamsGod = sDreamsJump = sDreamsNoclip = false;
            KeenTouchView_Message("sithewok off (you keep the items)");
        }
        else
        {
            return 0;
        }
        KeenDreams_TouchCheat(sDreamsGod, sDreamsJump, sDreamsNoclip);
        return 1;
    }
    if (s == "sithewok")
    {
        cheat.god = true;
        cheat.items = true;
        KeenTouchView_Message("sithewok: everything, and invincible");
    }
    else if (s == "sithewok noclip")
    {
        cheat.noclipping = !cheat.noclipping;
        KeenTouchView_Message(cheat.noclipping ? "sithewok: walk through walls ON (Keen 1-3: on the map only)" : "sithewok: walk through walls OFF");
    }
    else if (s == "sithewok jump")
    {
        cheat.jump = !cheat.jump;
        KeenTouchView_Message(cheat.jump ? "sithewok: endless jumping ON (Keen 1-3: on the pogo)" : "sithewok: endless jumping OFF");
    }
    else if (s == "sithewok off")
    {
        cheat.god = false;
        cheat.noclipping = false;
        cheat.jump = false;
        KeenTouchView_Message("sithewok off (you keep the items)");
    }
    else
    {
        return 0;
    }
    return 1;
}
