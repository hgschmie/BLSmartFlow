# Firmware releases

Release notes and original firmware downloads for BL Smart Flow+, starting with 1.1.0. Use the OTA image with the controller’s web updater and the full-flash image for a USB installation at offset `0x0`. A full-flash installation overwrites the controller’s flash, including stored settings.

## [2.2.1 — Clearer filter lifetime display](https://github.com/hgschmie/BLSmartFlow/releases/tag/v2.2.1)

Originally released 2026-12-01.

The Dashboard now spells out hours and minutes. For example, a fresh 1000-hour filter displays **1000 hours, 0 minutes remaining**. A single hour or minute uses the singular form.

Source commit [077db2d](https://github.com/hgschmie/BLSmartFlow/commit/077db2d6a3b3e990e006c2782cfaa8cade665d9e) records firmware 2.2.1.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.2.1/firmware-2.2.1.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.2.1/firmware-2.2.1-full.bin)

## [2.2.0 — Filter lifetime tracking](https://github.com/hgschmie/BLSmartFlow/releases/tag/v2.2.0)

Originally released 2026-12-01.

Set a filter lifetime in hours for each physical fan, including synchronized fans. Time at any nonzero commanded speed counts toward that fan’s total across restarts. The Dashboard warns at 100 and 10 hours remaining and shows **Replace filter** at zero. Reset that fan’s counter after replacing its filter, or set its lifetime to 0 to disable tracking.

This build was made between commits. The tag points to [077db2d](https://github.com/hgschmie/BLSmartFlow/commit/077db2d6a3b3e990e006c2782cfaa8cade665d9e), the first main-branch commit that includes these changes. Its source tree records version 2.2.1. The firmware downloads are the original 2.2.0 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.2.0/firmware-2.2.0.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.2.0/firmware-2.2.0-full.bin)

## [2.1.0 — End Post Print when a new print starts](https://github.com/hgschmie/BLSmartFlow/releases/tag/v2.1.0)

Originally released 2026-11-28.

The first `RUNNING` report from a new print cancels active Post Print timers and immediately returns each fan to its configured mode. The next end-of-print event can start a fresh timer.

Source commit [52be820](https://github.com/hgschmie/BLSmartFlow/commit/52be8201ed2d5a993eb59ea2fe14e809f36780b0) records firmware 2.1.0.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.1.0/firmware-2.1.0.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.1.0/firmware-2.1.0-full.bin)

## [2.0.0 — Live telemetry dashboard](https://github.com/hgschmie/BLSmartFlow/releases/tag/v2.0.0)

Originally released 2026-11-25.

The new Dashboard charts nozzle temperature and both commanded fan speeds. Choose five minutes, one hour, six hours, or 24 hours of history. Sampling continues while the browser is closed, and history starts fresh on reboot. Four tabs organize Dashboard, Settings, Fans, and WiFi. The Dashboard fan images still cancel active Post Print timers.

Source commit [2dd396a](https://github.com/hgschmie/BLSmartFlow/commit/2dd396ad1d8ee68ac2ca930edd1dd16ad64529b0) records firmware 2.0.0.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.0.0/firmware-2.0.0.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v2.0.0/firmware-2.0.0-full.bin)

## [1.6.4 — Debug logging controls](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.6.4)

Originally released 2026-11-23.

The **Debugging** switch now controls routine health, connection, and web/configuration logging. **Debug OnChange Events** adds fan speed and mode changes, and **MQTT Logging** adds printer reports. Both detailed switches use the master setting. The read-only diagnostics endpoint remains available with logging off.

Source commit [9c15e75](https://github.com/hgschmie/BLSmartFlow/commit/9c15e7535c31c72c7969a94cb109b4bee1e17eb9) records firmware 1.6.4.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.4/firmware-1.6.4.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.4/firmware-1.6.4-full.bin)

## [1.6.3 — Five-second health reports](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.6.3)

Originally released 2026-11-23.

The controller emits its serial health report every five seconds, making it easier to correlate brief fan or connection changes with the reported state.

This build was made between commits. The tag points to [9c15e75](https://github.com/hgschmie/BLSmartFlow/commit/9c15e7535c31c72c7969a94cb109b4bee1e17eb9), the first main-branch commit that includes these changes. Its source tree records version 1.6.4. The firmware downloads are the original 1.6.3 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.3/firmware-1.6.3.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.3/firmware-1.6.3-full.bin)

## [1.6.2 — Fan output diagnostics](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.6.2)

Originally released 2026-11-23.

Serial health reports and `/diagnostics` now include both commanded fan speeds, their active control modes, and nozzle temperature. Follow mode identifies the selected printer fan and its reported speed. Post Print reports the remaining seconds. Changes in fan output or mode also produce a rate-limited serial message.

This build was made between commits. The tag points to [9c15e75](https://github.com/hgschmie/BLSmartFlow/commit/9c15e7535c31c72c7969a94cb109b4bee1e17eb9), the first main-branch commit that includes these changes. Its source tree records version 1.6.4. The firmware downloads are the original 1.6.2 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.2/firmware-1.6.2.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.2/firmware-1.6.2-full.bin)

## [1.6.1 — Connection diagnostics](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.6.1)

Originally released 2026-11-23.

The read-only `/diagnostics` endpoint and periodic serial health reports help track restarts, Wi-Fi events, MQTT activity, free heap, and main-loop delays. A boot identifier lets you distinguish a restart from a temporary loss of reachability. Serial health reports are emitted every 15 seconds.

This build was made between commits. The tag points to [9c15e75](https://github.com/hgschmie/BLSmartFlow/commit/9c15e7535c31c72c7969a94cb109b4bee1e17eb9), the first main-branch commit that includes these changes. Its source tree records version 1.6.4. The firmware downloads are the original 1.6.1 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.1/firmware-1.6.1.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.1/firmware-1.6.1-full.bin)

## [1.6.0 — Wi-Fi recovery hotspot](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.6.0)

Originally released 2026-11-20.

A built-in setup hotspot opens immediately when there are no usable Wi-Fi settings, or after 30 seconds offline. The controller keeps retrying the saved network and closes the hotspot after a minute connected. Selecting an access point by SSID and signal strength allows recovery when a previously used BSSID disappears. Wi-Fi setup preserves printer and fan settings. The release also fixes uploading an existing build with PlatformIO’s `nobuild` target.

Source commit [4cd2565](https://github.com/hgschmie/BLSmartFlow/commit/4cd256520ecb71c865e9f8629e81035d90ac8d91) records firmware 1.6.0.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.0/firmware-1.6.0.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.6.0/firmware-1.6.0-full.bin)

## [1.5.0 — Live printer connection status](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.5.0)

Originally released 2026-11-08.

The web interface shows when the controller is connected to the printer, attempting a connection, or waiting to retry. The retry countdown uses the controller’s schedule. Missing printer settings, unavailable Wi-Fi, and stale telemetry each have a distinct status.

Source commit [83d357c](https://github.com/hgschmie/BLSmartFlow/commit/83d357cbd7a1820f1caed3ccdc98cfacd7056bbb) records firmware 1.5.0.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.5.0/firmware-1.5.0.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.5.0/firmware-1.5.0-full.bin)

## [1.4.1 — Cancel Post Print from the fan image](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.4.1)

Originally released 2026-11-07.

Click or tap a fan image during Post Print to end its countdown and resume normal control. This cancels both outputs when synchronized or just the selected output when independent. Post Print stays enabled for the next job.

Source commit [a0deb27](https://github.com/hgschmie/BLSmartFlow/commit/a0deb2786a19a08741684feb82071ceac72ae655) records firmware 1.4.1.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.4.1/firmware-1.4.1.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.4.1/firmware-1.4.1-full.bin)

## [1.4.0 — Printer fan speed mapping curves](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.4.0)

Originally released 2026-11-07.

Each following fan can map printer fan percentage to output percentage. A fan that needs 35% to start can map 1% input to 35% output and ramp to 100%. A stopped printer fan still maps to 0%. Each fan has its own graph and point editor, and switching between following and temperature control preserves both curves.

This build was made between commits. The tag points to [a0deb27](https://github.com/hgschmie/BLSmartFlow/commit/a0deb2786a19a08741684feb82071ceac72ae655), the first main-branch commit that includes these changes. Its source tree records version 1.4.1. The firmware downloads are the original 1.4.0 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.4.0/firmware-1.4.0.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.4.0/firmware-1.4.0-full.bin)

## [1.3.13 — Web access while the printer is offline](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.13)

Originally released 2026-11-07.

The controller serves its pages and continues fan control while the printer is offline or reconnecting. MQTT connection attempts run in the background, with a three-second wait after a failed attempt. Changing printer settings initiates a connection with the new values.

Source commit [43fb6eb](https://github.com/hgschmie/BLSmartFlow/commit/43fb6eb1ae95d252e806811d952ebc64bc640715) records firmware 1.3.13.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.13/firmware-1.3.13.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.13/firmware-1.3.13-full.bin)

## [1.3.12 — Compact fan speed and duration fields](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.12)

Originally released 2026-10-23.

Fan percentage fields fit three digits and Post Print duration fields fit four, with room for the number controls. The Post Print duration label now spells out **seconds**.

Source commit [223eea4](https://github.com/hgschmie/BLSmartFlow/commit/223eea462e0bd64e0fb133b1866830b2f76d6e3a) records firmware 1.3.12.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.12/firmware-1.3.12.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.12/firmware-1.3.12-full.bin)

## [1.3.11 — Wider printer information fields](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.11)

Originally released 2026-10-23.

Printer IP, access code, and serial number fields now have more horizontal space. Their text uses the same size as the fan settings fields.

This build was made between commits. The tag points to [223eea4](https://github.com/hgschmie/BLSmartFlow/commit/223eea462e0bd64e0fb133b1866830b2f76d6e3a), the first main-branch commit that includes these changes. Its source tree records version 1.3.12. The firmware downloads are the original 1.3.11 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.11/firmware-1.3.11.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.11/firmware-1.3.11-full.bin)

## [1.3.10 — Wider desktop settings](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.10)

Originally released 2026-10-23.

The Settings panel now matches the Fan Graph panel’s width on desktop. The firmware footer lines up with both panels, and the narrow-screen layout is preserved.

This build was made between commits. The tag points to [223eea4](https://github.com/hgschmie/BLSmartFlow/commit/223eea462e0bd64e0fb133b1866830b2f76d6e3a), the first main-branch commit that includes these changes. Its source tree records version 1.3.12. The firmware downloads are the original 1.3.10 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.10/firmware-1.3.10.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.10/firmware-1.3.10-full.bin)

## [1.3.9 — Save notifications and printer settings](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.9)

Originally released 2026-10-23.

Save notifications appear at the top right. Printer Information uses the same label typography as the fan controls, adds spacing below the heading, and stacks its fields on narrow screens.

This build was made between commits. The tag points to [223eea4](https://github.com/hgschmie/BLSmartFlow/commit/223eea462e0bd64e0fb133b1866830b2f76d6e3a), the first main-branch commit that includes these changes. Its source tree records version 1.3.12. The firmware downloads are the original 1.3.9 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.9/firmware-1.3.9.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.9/firmware-1.3.9-full.bin)

## [1.3.8 — Versioned OTA filenames](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.8)

Originally released 2026-10-23.

The build produces a versioned OTA image such as `firmware-1.3.8.bin`, making it easier to select the intended update. Debugging switches now use the same label size and spacing as fan controls.

This build was made between commits. The tag points to [223eea4](https://github.com/hgschmie/BLSmartFlow/commit/223eea462e0bd64e0fb133b1866830b2f76d6e3a), the first main-branch commit that includes these changes. Its source tree records version 1.3.12. The firmware downloads are the original 1.3.8 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.8/firmware-1.3.8.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.8/firmware-1.3.8-full.bin)

## [1.3.7 — Fan settings layout](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.7)

Originally released 2026-10-23.

Switches and their descriptions sit on the left, with speed and duration fields on the right. Independent fan sections are labeled **Fan 1** and **Fan 2**. The shared settings need no fan heading when synchronization is on.

This build was made between commits. The tag points to [223eea4](https://github.com/hgschmie/BLSmartFlow/commit/223eea462e0bd64e0fb133b1866830b2f76d6e3a), the first main-branch commit that includes these changes. Its source tree records version 1.3.12. The firmware downloads are the original 1.3.7 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.7/firmware-1.3.7.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.7/firmware-1.3.7-full.bin)

## [1.3.6 — Post Print fan timers](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.3.6)

Originally released 2026-10-23.

Configure how long each fan should run after a print and at what speed. A completed, failed, or idle report after a running print starts the timer. The fan indicator shows the remaining seconds. When the timer expires, the fan resumes normal control. A reset or loss of communication clears the countdown.

This build was made between commits. The tag points to [223eea4](https://github.com/hgschmie/BLSmartFlow/commit/223eea462e0bd64e0fb133b1866830b2f76d6e3a), the first main-branch commit that includes these changes. Its source tree records version 1.3.12. The firmware downloads are the original 1.3.6 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.6/firmware-1.3.6.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.3.6/firmware-1.3.6-full.bin)

## [1.2.5 — Printer fan speed rounding](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.2.5)

Originally released 2026-10-23.

Part, auxiliary, and chamber fan readings now match Bambu Studio’s 10% steps, so a 70% setting displays as 70%. The two fan images stay aligned when only one output follows a printer fan.

Source commit [7daf89a](https://github.com/hgschmie/BLSmartFlow/commit/7daf89a55a7eda352d927893c9ec8b7c33d5e739) records firmware 1.2.5.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.2.5/firmware-1.2.5.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.2.5/firmware-1.2.5-full.bin)

## [1.2.4 — Follow a printer fan](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.2.4)

Originally released 2026-10-23.

Each output can follow the printer’s part cooling, auxiliary, chamber/exhaust, or hotend/heatbreak fan. The fan indicators show the selected source. Enabling **Follow Printer Fan** turns off Static Fan Speed. Switching both off returns the output to its temperature curve. Following starts at 0% until the first report and retains the last reading across disconnects.

This build was made between commits. The tag points to [7daf89a](https://github.com/hgschmie/BLSmartFlow/commit/7daf89a55a7eda352d927893c9ec8b7c33d5e739), the first main-branch commit that includes these changes. Its source tree records version 1.2.5. The firmware downloads are the original 1.2.4 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.2.4/firmware-1.2.4.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.2.4/firmware-1.2.4-full.bin)

## [1.1.3 — Synchronize Fans switch](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.1.3)

Originally released 2026-10-23.

The **Synchronize Fans** label now sits beside the switch in heading-size text. The separate Fan Control heading has been removed.

Source commit [c6af767](https://github.com/hgschmie/BLSmartFlow/commit/c6af76714d3ba68a908870809e7b07c57e257cec) records firmware 1.1.3.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.1.3/firmware-1.1.3.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.1.3/firmware-1.1.3-full.bin)

## [1.1.1 — Fan curve editing and save feedback](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.1.1)

Originally released 2026-10-23.

Select a point on either curve to edit it, even when the other fan is selected. Graphical switches control synchronization and curve selection. Successful saves show a brief notification. The web interface now displays the name **BL Smart Flow+**.

This build was made between commits. The tag points to [c6af767](https://github.com/hgschmie/BLSmartFlow/commit/c6af76714d3ba68a908870809e7b07c57e257cec), the first main-branch commit that includes these changes. Its source tree records version 1.1.3. The firmware downloads are the original 1.1.1 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.1.1/firmware-1.1.1.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.1.1/firmware-1.1.1-full.bin)

## [1.1.0 — Independent fan control](https://github.com/hgschmie/BLSmartFlow/releases/tag/v1.1.0)

Originally released 2026-10-23.

Each output can now use its own nozzle-temperature curve and static speed. **Both fans synchronized** is on by default, including after an upgrade. Switch it off to edit each fan separately. Switching it back on applies Fan 1’s settings to both outputs and keeps Fan 2’s settings for later.

This build was made between commits. The tag points to [c6af767](https://github.com/hgschmie/BLSmartFlow/commit/c6af76714d3ba68a908870809e7b07c57e257cec), the first main-branch commit that includes these changes. Its source tree records version 1.1.3. The firmware downloads are the original 1.1.0 images.

[OTA update](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.1.0/firmware-1.1.0.bin) · [USB full-flash image, offset `0x0`](https://github.com/hgschmie/BLSmartFlow/releases/download/v1.1.0/firmware-1.1.0-full.bin)
