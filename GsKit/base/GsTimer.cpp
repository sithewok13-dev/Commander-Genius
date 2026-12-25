/*
 * CTimer.cpp
 *
 * \Created on: 26.03.2009
 * \Authors: gerstrong, Scott, NY00123
 */

#include <SDL.h>
#include <base/GsLogging.h>

#include "GsTimer.h"

#if defined(KEEN_IOS_TOUCH) && defined(__APPLE__)
#include <CoreFoundation/CoreFoundation.h>

// Added: Keen for iOS. The game runs on the main thread, so its waits (the
// frame limit with VSync off, the pause while the app is away) are spent in
// the main run loop, as UIKit needs, rather than asleep: a sleeping main
// thread has UIKit hold touches back, for seconds. Within 0.2 ms of the end
// the rest is slept, as the run loop can't time that finely.
void GsIOS_WaitRunLoop(const Uint32 ms)
{
    const Uint64 freq = SDL_GetPerformanceFrequency();
    const Uint64 until = SDL_GetPerformanceCounter() + Uint64(ms) * freq / 1000;
    for(;;)
    {
        const Uint64 now = SDL_GetPerformanceCounter();
        if(now >= until)
            return;
        const double left = double(until - now) / double(freq);
        if(left <= 0.0002)
            break;
        // (no sources to wait on, which shouldn't happen under UIKit: sleep)
        if(CFRunLoopRunInMode(kCFRunLoopDefaultMode, left - 0.0001, true) == kCFRunLoopRunFinished)
            break;
    }
    const Uint64 now = SDL_GetPerformanceCounter();
    if(now < until)
        SDL_Delay(Uint32(((until - now) * 1000 + freq - 1) / freq));
}
#endif

const auto MIN_FPS = 10.0f;
const auto MAX_FPS = 120.0f;

CTimer::CTimer() :
mRenderLatency(1000.0f/DEFAULT_FPS),
mLogicLatency(1000.0f/DEFAULT_LPS_VORTICON)
{
#if defined(WIZ)
	WIZ_ptimer_init();
#endif
	setFPS(DEFAULT_LPS_VORTICON);
    gLogging.textOut(FONTCOLORS::GREEN, "Starting timer driver...\n");
    ResetSecondsTimer();
}


void CTimer::setFPS( const float fps )
{
    const auto fpsResult = (fps <= MIN_FPS) ? MIN_FPS :
                           (fps >= MAX_FPS) ? MAX_FPS : fps;

    mRenderLatency = (1000.0f / fpsResult);
}

void CTimer::setLPS( const float lps )
{
    mLogicLatency = 1000.0f / static_cast<float>(lps);
}



//////////////////////////////////////////////////////////
// Those are for measuring the time in the game itself. //
//////////////////////////////////////////////////////////
void CTimer::ResetSecondsTimer(void)
{
	m_LastSecTime = timerTicks();
}

// will return nonzero once per second
bool CTimer::HasSecElapsed(void)
{
	unsigned int CurTime = timerTicks();

	if ((signed int)(CurTime - m_LastSecTime) >= MSPERSEC)
	{
		m_LastSecTime = CurTime;
		return true;
	}
	return false;
}

bool CTimer::HasTimeElapsed(int msecs)
{
	unsigned int CurTime = timerTicks();

	if ((signed int)(CurTime - m_LastSecTime) >= msecs)
	{
		m_LastSecTime = CurTime;
		return true;
	}
	return false;
}

CTimer::~CTimer()
{
#if defined(WIZ)
	WIZ_ptimer_cleanup();
#endif
}
