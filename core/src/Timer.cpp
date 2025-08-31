#include "../include/Timer.h"
#define WIN32_LEAN_AND_MEAN //used for windows.h to keep program size smaller
#include <Windows.h>


Timer::Timer(): RateToSeconds(0.0), TickFreq(0), StartClock(0), ElapsedSeconds(0.0f)
{
	uint64_t rate;
	QueryPerformanceFrequency((LARGE_INTEGER*)&rate); 
	RateToSeconds = 1.0 / (double)rate;
	TickFreq = rate;
}

void Timer::BeginTimer()
{
	StartClock = GetTicks();
}

void Timer::EndTimer()
{
	const uint64_t endClock = GetTicks();
	if (endClock == StartClock || StartClock == 0)
	{
		ElapsedSeconds = 0.00000001f;
	}
	else
	{
		const uint64_t ticks = endClock - StartClock;
		ElapsedSeconds = (float)((double)ticks * RateToSeconds); 
	}
}

uint64_t Timer::GetTicks()
{
	uint64_t currentTicks = 0;
	QueryPerformanceCounter((LARGE_INTEGER*)&currentTicks);
	return currentTicks;
}
