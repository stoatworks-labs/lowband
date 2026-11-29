#pragma once

/**
	The raster's clock: seconds since the plugin's first frame, in double,
	from whatever the host hands SetTime. Copied from colourunder (standards'
	before it), with colourunder's two Resolume fixes at the end of this
	comment; only the video frame that seeds the noise reads it.

	Three problems, all inherited from the fleet.

	**What unit is the host's clock in?** The FFGL header never says. Resolume
	sends milliseconds; the offline harness and oxbow send seconds. The unit is
	voted on against a steady wall clock over the first few frames (readout's
	voting, by way of cadence) and then stuck to. The harness DECLARES its
	unit, because it renders as fast as the GPU allows and there is nothing
	for the voting to measure.

	**Resolume's clock overflows a float.** It has been measured at ~499
	million ms, where a float resolves ~0.03 s -- more than a field. So the
	clock is kept as an origin and an offset in double, the field index is
	decided in double (`model::FieldAt`) and nothing absolute ever reaches a
	shader.

	**The raster cannot be clamped the way an envelope can.** Cadence and the
	rest clamp every frame's delta into [1/240, 1/24] s. Here that would put
	the raster out of step with real time -- the harness drives the host at
	144 frames a second and at 23.976 -- and the capacitor's trajectory
	would stop being a function of elapsed time. So a delta is believed
	unless it is backwards or longer than half a second -- a scrub, a loop, a
	stall -- in which case the clock steps on by one nominal frame and
	carries on from there. The raster sees a continuous clock either way.

	Two more, from Resolume (colourunder 0.2.1's, unchanged).

	**Resolume draws each instant two or more times** -- the output, the
	preview, a thumbnail -- with SetTime repeating the same time. Once the
	unit is settled a repeat moves nothing anyway (the clock is the host's);
	but before that the clock runs on the wall clock, which moves between the
	draws, so the preview and the output could show different video frames
	of noise. A host time that moved by less than kRepeatSeconds (and not
	backwards) is the same instant again: nothing moves, not even the vote's
	memory, for up to kMaxRepeats in a row, and Repeated() says so (the
	plugin shows the deck's last picture again rather than run the engine on
	the same field). More than that is a host clock that has stopped, and
	every call counts again.

	**The frame the unit is settled on** used to take its step ACROSS the two
	clocks: the host's time, scaled, less the wall clock's last reading. With
	Resolume's huge clock that was a jump (one nominal frame, whatever the
	real one was); with a host clock that started up to half a second before
	the plugin's first frame it was believed, a step of that much. That frame
	now steps on the wall clock, as the frames before it did, and the host's
	clock is measured from there.
*/
namespace lowband
{
class Clock
{
public:
	/// Advance to this frame. `hostTime` is whatever the host last handed to
	/// SetTime, or negative if it never has.
	void Update( double hostTime );

	/// Declare the host's unit instead of letting Update infer it.
	void SetScaleForTest( double scale )
	{
		clockScale = scale;
	}

	/// standards' offline clock check's negative control (no lbtest check
	/// uses it, --clock included): keep the arithmetic in float, the way an
	/// absolute host clock would be if it reached a shader.
	void SetFloatForTest( bool on )
	{
		useFloat = on;
	}

	/// lbtest --clock: read the wall clock from here, not steady_clock, so a
	/// host's cadence can be played exactly and without sleeping.
	void SetWallForTest( double seconds )
	{
		wallForced        = true;
		wallForcedSeconds = seconds;
	}

	/// Seconds since the first frame. Monotonic.
	double Now() const
	{
		return now;
	}

	/// True on a frame whose delta was not believed.
	bool Jumped() const
	{
		return jumped;
	}

	/// True when the last Update was the same instant drawn again (and the
	/// clock held still for it): at most kMaxRepeats calls in a row.
	bool Repeated() const
	{
		return repeated;
	}

	/// True until the first Update.
	bool Fresh() const
	{
		return lastScaled < 0.0 && !started;
	}

	double ClockScale() const
	{
		return clockScale;
	}

	void Reset();

	/// Longer than this between two frames is a jump, not a frame.
	static constexpr double kMaxFrameSeconds = 0.5;
	/// What a jump advances the clock by.
	static constexpr double kNominalFrameSeconds = 1.0 / 60.0;
	/// A host time that moved by less than this is the same instant drawn
	/// again (the fleet's figure).
	static constexpr double kRepeatSeconds = 0.0005;
	/// More repeats in a row than this is a host clock that has stopped.
	static constexpr int kMaxRepeats = 8;

private:
	/// The clock's step to this scaled reading, believed or a jump.
	void advance( double scaled );

	int repeatRun            = 0;
	bool repeated            = false;
	bool wallForced          = false;
	double wallForcedSeconds = 0.0;

	double clockScale   = 0.0;///< 0 undecided, 1 seconds, 0.001 milliseconds
	int secondsVotes    = 0;
	int millisVotes     = 0;
	double lastRawTime  = -1.0;
	double lastWallTime = -1.0;

	bool started      = false;
	double lastScaled = -1.0;
	double anchor     = 0.0;///< the scaled host time the current run started at
	double offset     = 0.0;///< the clock's value at that moment
	double now        = 0.0;
	bool jumped       = false;
	bool useFloat     = false;
};

} // namespace lowband
