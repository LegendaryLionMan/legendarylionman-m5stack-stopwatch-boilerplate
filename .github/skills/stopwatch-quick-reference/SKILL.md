---
name: stopwatch-quick-reference
description: Create or update the printable quick-reference.html owner card or a firmware-backed browser setup companion for an M5Stack StopWatch app.
---

# StopWatch quick reference

1. Read the shipped controls and setup behavior in firmware and the [requirements](../../../00.%20Requirements/REQUIREMENTS.md). Update the [HTML card](../../../quick-reference.html) so each button, gesture, display state, and recovery step matches the build.
2. Put the everyday controls first. If the watch screen is complex, add an annotated image of the relevant build. Keep bench commands in a clearly titled diagnostics section or link to the developer setup.
3. Keep the owner card available offline. For an app with a supported setup or diagnostics transport, document how to connect and recover. Tie browser fields and actions to the implemented device protocol, handle denial, disconnect and unsupported capabilities, and keep saved credentials out of the displayed diagnostics.
4. Open the page directly in a browser, check a narrow viewport and print output, and test any live controls against the supported firmware. Record browser and watch evidence in the [test matrix](../../../03.%20Testing/TESTING.md).
