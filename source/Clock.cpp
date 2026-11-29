#include "Clock.h"

#include <chrono>

namespace lowband
{
namespace
{
/// Frames that must agree before the host's clock unit is settled.
constexpr int kClockVotes = 4;

double wallSeconds()
{
	using namespace std::chrono;
	static const steady_clock::time_point start = steady_clock::now();
	return duration_cast< duration< double > >( steady_clock::now() - start ).count();
}
} // namespace

void Clock::Update( double hostTime )
{
	jumped   = false;
	repeated = false;

	//The same instant drawn again (Clock.h): checked first, so neither the
	//clock, the vote nor the last host time sees it.
	if( hostTime >= 0.0 && lastRawTime >= 0.0 )
	{
		const double unit  = clockScale != 0.0 ? clockScale : 1.0;
		const double moved = ( hostTime - lastRawTime ) * unit;
		if( moved >= 0.0 && moved < kRepeatSeconds )
		{
			if( ++repeatRun <= kMaxRepeats )
			{
				repeated = true;
				return;
			}
		}
		else
			repeatRun = 0;
	}

	const double wall = wallForced ? wallForcedSeconds : wallSeconds();
	double scaled     = wall;
	bool settledNow   = false;
	auto hostSeconds  = [ this ]( double raw ) {
		return useFloat ? static_cast< double >( static_cast< float >( raw ) * static_cast< float >( clockScale ) ) : raw * clockScale;
	};

	if( hostTime >= 0.0 )
	{
		//The voting: the ratio of the host's delta to a steady clock's names
		//the unit outright, and nothing plausible sits between ~1 and ~1000.
		if( clockScale == 0.0 && lastRawTime >= 0.0 && lastWallTime >= 0.0 )
		{
			const double hostDelta = hostTime - lastRawTime;
			const double wallDelta = wall - lastWallTime;
			if( hostDelta > 0.0 && wallDelta >= 0.0005 )
			{
				const double ratio = hostDelta / wallDelta;
				if( ratio > 0.1 && ratio < 10.0 )
					++secondsVotes;
				else if( ratio > 100.0 && ratio < 10000.0 )
					++millisVotes;
				if( secondsVotes >= kClockVotes || millisVotes >= kClockVotes )
				{
					clockScale = millisVotes > secondsVotes ? 0.001 : 1.0;
					settledNow = true;
				}
			}
		}
		lastRawTime  = hostTime;
		lastWallTime = wall;

		//Until the unit is settled, run on the wall clock: wrong in origin,
		//right in rate. The frame it is settled on still runs on the wall
		//clock (below), so its step is not taken across the two.
		if( clockScale != 0.0 && !settledNow )
			scaled = hostSeconds( hostTime );
	}

	if( !started )
	{
		started    = true;
		anchor     = scaled;
		offset     = 0.0;
		now        = 0.0;
		lastScaled = scaled;
		return;
	}

	advance( scaled );

	//From the next frame on, the host's clock, measured from here: the
	//clock carries on from the wall clock's last reading.
	if( settledNow )
	{
		anchor     = hostSeconds( hostTime );
		offset     = now;
		lastScaled = anchor;
	}
}

void Clock::advance( double scaled )
{
	const double delta = scaled - lastScaled;
	if( delta < 0.0 || delta > kMaxFrameSeconds )
	{
		//A scrub, a loop or a stall. Step on by one nominal frame and
		//measure from here.
		jumped = true;
		offset = now + kNominalFrameSeconds;
		anchor = scaled;
		now    = offset;
	}
	else if( useFloat )
		now = static_cast< double >( static_cast< float >( offset ) + ( static_cast< float >( scaled ) - static_cast< float >( anchor ) ) );
	else
		//Origin and offset rather than a running sum of deltas: the sum
		//would carry every delta's rounding forever, this carries one.
		now = offset + ( scaled - anchor );

	lastScaled = scaled;
}

void Clock::Reset()
{
	started    = false;
	lastScaled = -1.0;
	anchor     = 0.0;
	offset     = 0.0;
	now        = 0.0;
	jumped     = false;
	repeated   = false;
	//clockScale, the last host time and the repeat run survive: the host
	//has not changed.
}

} // namespace lowband
