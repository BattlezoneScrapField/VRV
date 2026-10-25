# MPI pilot boarding trace

The local test package includes `vrv_boarding_trace.enable.txt`. In Strategy
MPI it records a `BoardingProbe attempt` when the engine calls `PreGetIn` in
world zero. On the next mission turn it records `BoardingProbe result` with
`craftHasPilot`, and it records person removal callbacks. The probe does not
change an order, pilot, or craft. The separate world-zero guard for allied AI
pilot team assignment is a gameplay correction.

To check the reported disappearing pilot, let an AI pilot walk to an empty
allied craft, close the game, then read `VRV.log` locally. `craftHasPilot=1`
means the pilot entered despite the walking model vanishing. `craftHasPilot=0`
after an attempt means boarding failed or the craft changed before the next
turn. If there is no attempt line, the engine did not reach the DLL's entry
callback, so investigate the pilot's order, target and death/removal path.

The next-turn handle check is local diagnostic state. It is not serialized in
a save or join and does not establish two-client synchronization on its own.
