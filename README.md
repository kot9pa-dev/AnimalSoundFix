# Animal Sound Fix

Client-side mod for DayZ 1.30. Brings back distant animal sounds that the game fails to trigger.

## "But it was fixed in 1.30!"

Officially, yes. The bug was reported on April 14, confirmed on April 28 and closed on August 13 as "Resolved for 1.30", two months before 1.30 stable came out. The bear was not informed.

## A few examples from my own test

Not a full list: I logged four sounds from three species on a local 1.30.164484 server. Other animals were not measured, so your results may differ.

- Bear, roar made to be heard at 650 m: triggered only within 50 m. If you can hear it, it's already too late.
- Roe deer, bark made for 650-800 m: triggered only within 200 m.
- Bear mumbling to itself, made for 140 m: triggered from over 1 km away. Nobody can hear it, but it's trying its best.
- Cow, moo made for 650 m: worked at any distance. Be like the cow.

## What the mod does

- Animals farther than 100 m call every 30-90 seconds. Closer ones are left to the game.
- If the game plays a distant call itself, the mod waits instead of doubling it.
- Works with all vanilla animals that have distant calls and with modded ones based on AnimalBase. No hardcoded lists, sounds are read from configs.
- Forest, wind and buildings affect the sound as usual.
- Client-side only. Does not replace the vanilla sound system.

Remove this mod once the issue is fixed. Fixed as in "works", not as in "Resolved".

Feel free to use, modify and repack. No rights reserved.
