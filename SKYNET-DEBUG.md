# SkyNet Debug v001

Diagnostic branch for PS4 Pro firmware 11.00 / GoldHEN, based on upstream 56f7f84. Repro: clean app data, foreground only, built-in Big Buck Bunny connection test. Do not start optional background worker. Back up data before installing or testing. The upstream test package may replace the installed app because its title ID is unchanged.

Look for SKYNET V001 markers in /data/null-store/torrent.log. Collect app.log, installer.log, network.log and torrent.log immediately after the test. The last BEGIN without a matching END identifies a candidate, not proof of fault. statvfs logs SDK layout, guard changes and overflow; the structure is zero-initialized and surrounded by guard storage (a diagnostic perturbation that may mask a stack overwrite). The original storage arithmetic and transfer logic remain unchanged. Debug markers are flushed and fsync is attempted; this can perturb timing. No signal handler or raw dump collection is installed in this revision. Test only with open/licensed content.

Build using the existing Build workflow; if Actions are disabled on the fork, enable them on the repository's Actions tab, then manually run Build on skynet-debug-v001. The NULL_store-PS4 artifact contains the package and checksum.

## v002

On PS4 11.00, v001 statvfs returned success with all-zero geometry and intact guards. v002 adds a sentinel-filled repeat probe, logs changed bytes, rejects invalid geometry, and permits the zero-geometry case only for an explicit built-in Big Buck Bunny connection test whose infohash and metadata dimensions match the known public torrent. The test stops after one verified piece. Verify at least 300 MiB free on the console manually before testing. Other jobs fail closed on unknown storage. Do not start the background worker. Use a fresh data folder (or a new diagnostic job with no verified pieces). This is an isolation experiment, not a production free-space fix. No signal handler installed.

## v003

Physical v002 confirmed a crash after resolver abort BEGIN slot=0, without a matching END. All ten trackers in that test were UDP, so HTTP slot 0 had no worker. Also statvfs sentinel test changed zero bytes. v003 omits sceNetResolverAbort only for the explicit hash-pinned Big Buck Bunny one-piece diagnostic; keep the cooperative quit flag, close peer connections, join started threads, then destroy resolvers and pool in existing order. Added discovery thread entry/exit logs. Wait for natural shutdown (a synchronous DNS operation may delay it); if hung, save trace rather than forcing repeated network actions. v002 storage restrictions remain. No production fix or guarantee yet.
