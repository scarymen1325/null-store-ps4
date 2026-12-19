# SkyNet Debug v001

Diagnostic branch for PS4 Pro firmware 11.00 / GoldHEN, based on upstream 56f7f84. Repro: clean app data, foreground only, built-in Big Buck Bunny connection test. Do not start optional background worker. Back up data before installing or testing. The upstream test package may replace the installed app because its title ID is unchanged.

Look for SKYNET V001 markers in /data/null-store/torrent.log. Collect app.log, installer.log, network.log and torrent.log immediately after the test. The last BEGIN without a matching END identifies a candidate, not proof of fault. statvfs logs SDK layout, guard changes and overflow; the structure is zero-initialized and surrounded by guard storage (a diagnostic perturbation that may mask a stack overwrite). The original storage arithmetic and transfer logic remain unchanged. Debug markers are flushed and fsync is attempted; this can perturb timing. No signal handler or raw dump collection is installed in this revision. Test only with open/licensed content.

Build using the existing Build workflow; if Actions are disabled on the fork, enable them on the repository's Actions tab, then manually run Build on skynet-debug-v001. The NULL_store-PS4 artifact contains the package and checksum.
