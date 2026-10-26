# Live MPI observation

After `Start-MpiPair.ps1`, run `tools/diag/Watch-MpiLive.ps1` to observe the
recorded pair without closing either game. It follows both VRV and engine
logs with read/write/delete sharing and records process CPU, memory and a
small native world/turn/TPS sample once a second. The native getter signature
must match before native fields are read. No game memory is written, no
threads are suspended and no dump or injected code is used.

The default observation lasts at most 30 minutes and stops when the original
pair exits. Add `-Seconds N` to change that bound (up to one hour), or create
an empty `stop` file in the capture directory. `-IncludeExisting` captures
the current log history too; by default it follows new bytes from attachment.
Log rotation and truncation create separate capture epochs.

Captures stay under the private `.freebuff/vrv-mpi-lab/live` directory:
`samples.jsonl`, selected `events.jsonl`, raw log copies and `status.json`.
The copied-log budget is 128 MiB. Up to 64 small destination-slot samples may
be taken for fresh ObjectTrace failures. Historical saved-reference keys are
never treated as current memory addresses. Raw logs can contain private
lobby data and are not part of the source repository or published package.

These samples are asynchronous observations, not coherent world dumps or
cross-peer checksums. A turn difference can show catch-up delay but does not
prove a deterministic state divergence. Native resync, lag and cleanup log
events supply separate evidence. A full dump can briefly pause the target;
the observer does not create one automatically.

`tools/Test-MpiLive.ps1` verifies simultaneous writer/reader access, incremental
and partial-line handling, truncation and replacement with a larger file.
