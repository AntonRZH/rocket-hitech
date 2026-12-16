<!-- What the next release adds, in a few lines for the players: the release workflow (loaf.yml) puts it at the top of
the release's notes. Emptied (this comment kept) once the release is out. -->
- The roll keys (R8 R16 R32) no longer cut the break: a roll tapped short never drops the sound for a millisecond, a roll
  held across a break change plays on with the new break, and GATE or BRK SEQ's STOP no longer silence or freeze a roll.
- A break change no longer drops out for a split second when the generator's FILL, CHAOS, BRK SEQ or a key plays a slice
  of the new break's second bar right as it comes in: that slice's twin in the first bar plays on time instead.
