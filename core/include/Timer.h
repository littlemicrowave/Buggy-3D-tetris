#pragma once
#include <cstdint>
class Timer {
public:
	Timer();

	void BeginTimer();
	void EndTimer();
	
	inline float GetElapsedSeconds() const { return ElapsedSeconds; }

	static uint64_t GetTicks();
private:
	float ElapsedSeconds;
	double RateToSeconds;
	uint64_t StartClock;
	uint64_t TickFreq;

};